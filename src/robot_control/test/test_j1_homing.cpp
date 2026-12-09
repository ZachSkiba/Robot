#include <chrono>
#include <cmath>

#include <gtest/gtest.h>

#include "robot_control/j1_homing.hpp"

namespace
{

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 2.0 * kPi;
constexpr double kJ1MaxTravelRad = 175.0 * kPi / 180.0;
const std::chrono::milliseconds kSamplePeriod{100};

robot_control::J1HomingConfig make_config()
{
  robot_control::J1HomingConfig config;
  config.hall_active_polarity = robot_control::J1HallPolarity::ActiveLow;
  config.search_direction = 1;
  config.search_speed_rad_s = 0.1;
  config.approach_speed_rad_s = 0.02;
  config.backoff_clearance_rad = 0.05;
  config.max_backoff_travel_rad = 0.3;
  config.max_total_travel_rad = 2.0 * kJ1MaxTravelRad;
  config.max_encoder_delta_per_sample_rad = 0.2;
  config.stable_samples = 3;
  config.timeout = std::chrono::seconds{20};
  return config;
}

class HomingHarness
{
public:
  HomingHarness()
  : config(make_config()), homing(config)
  {
    homing.start(now);
  }

  robot_control::J1HomingOutput sample(
    bool electrical_level,
    double encoder_delta = 0.0,
    bool motion_permitted = true,
    bool motion_stopped = true)
  {
    encoder_angle = std::fmod(encoder_angle + encoder_delta + kTwoPi, kTwoPi);
    now += kSamplePeriod;
    return homing.update(
      now, electrical_level, encoder_angle, true, motion_permitted, motion_stopped);
  }

  void qualify_inactive_sensor()
  {
    sample(true);
    sample(true);
    sample(true);
  }

  robot_control::J1HomingConfig config;
  robot_control::J1Homing homing;
  robot_control::J1Homing::TimePoint now{};
  double encoder_angle{1.0};
};

robot_control::J1HomingOutput complete_home(HomingHarness & harness)
{
  harness.qualify_inactive_sensor();

  auto output = harness.sample(false);
  harness.sample(false);
  output = harness.sample(false);
  EXPECT_EQ(output.state, robot_control::J1HomingState::StopBeforeBackoff);
  EXPECT_TRUE(output.request_controlled_stop);

  output = harness.sample(false);
  EXPECT_EQ(output.state, robot_control::J1HomingState::BackingOff);
  EXPECT_LT(output.requested_velocity_rad_s, 0.0);

  harness.sample(false, -0.01);
  harness.sample(false, -0.01);
  harness.sample(true, -0.01);
  harness.sample(true, -0.01);
  output = harness.sample(true, -0.01);
  EXPECT_EQ(output.state, robot_control::J1HomingState::BackingOff);

  harness.sample(true, -0.01);
  harness.sample(true, -0.01);
  harness.sample(true, -0.01);
  harness.sample(true, -0.01);
  output = harness.sample(true, -0.01);
  EXPECT_EQ(output.state, robot_control::J1HomingState::StopBeforeReapproach);

  output = harness.sample(true);
  EXPECT_EQ(output.state, robot_control::J1HomingState::Reapproaching);
  EXPECT_GT(output.requested_velocity_rad_s, 0.0);

  harness.sample(false, 0.01);
  harness.sample(false, 0.01);
  output = harness.sample(false, 0.01);
  EXPECT_EQ(output.state, robot_control::J1HomingState::StopAtHome);
  EXPECT_TRUE(output.request_controlled_stop);

  output = harness.sample(false);
  EXPECT_EQ(output.state, robot_control::J1HomingState::Homed);
  EXPECT_TRUE(output.home_reference_captured);
  EXPECT_NEAR(output.encoder_angle_at_home_rad, harness.encoder_angle, 1e-12);
  return output;
}

}  // namespace

TEST(J1HomingTest, RequiresExplicitSensorPolarity)
{
  auto config = make_config();
  config.hall_active_polarity = robot_control::J1HallPolarity::Unconfigured;
  robot_control::J1Homing homing(config);
  homing.start({});

  const auto output = homing.update({}, true, 0.0, true, true, true);

  EXPECT_EQ(output.state, robot_control::J1HomingState::Failed);
  EXPECT_EQ(output.failure, robot_control::J1HomingFailure::InvalidConfiguration);
  EXPECT_TRUE(output.request_controlled_stop);
}

TEST(J1HomingTest, RejectsHomingTravelBudgetBeyondMechanicalRange)
{
  auto config = make_config();
  config.max_total_travel_rad = kTwoPi;
  robot_control::J1Homing homing(config);
  homing.start({});

  const auto output = homing.update({}, true, 0.0, true, true, true);

  EXPECT_EQ(output.state, robot_control::J1HomingState::Failed);
  EXPECT_EQ(output.failure, robot_control::J1HomingFailure::InvalidConfiguration);
  EXPECT_TRUE(output.request_controlled_stop);
}

TEST(J1HomingTest, SearchesDebouncesBacksOffAndCapturesEncoderReference)
{
  HomingHarness harness;

  const auto output = complete_home(harness);
  EXPECT_EQ(output.state, robot_control::J1HomingState::Homed);
  const auto subsequent = harness.homing.update(
    harness.now + kSamplePeriod, false, harness.encoder_angle, true, true, true);
  EXPECT_EQ(subsequent.state, robot_control::J1HomingState::Homed);
  EXPECT_FALSE(subsequent.home_reference_captured);
}

TEST(J1HomingTest, BacksOffWhenSensorIsAlreadyActiveAtStartup)
{
  HomingHarness harness;
  auto output = harness.sample(false);
  harness.sample(false);
  output = harness.sample(false);

  EXPECT_EQ(output.state, robot_control::J1HomingState::StopBeforeBackoff);
  output = harness.sample(false);
  EXPECT_EQ(output.state, robot_control::J1HomingState::BackingOff);

  harness.sample(false, -0.01);
  harness.sample(false, -0.01);
  harness.sample(true, -0.01);
  harness.sample(true, -0.01);
  output = harness.sample(true, -0.01);
  EXPECT_FALSE(output.state == robot_control::J1HomingState::Searching);
  EXPECT_EQ(output.state, robot_control::J1HomingState::BackingOff);

  harness.sample(true, -0.01);
  harness.sample(true, -0.01);
  harness.sample(true, -0.01);
  harness.sample(true, -0.01);
  output = harness.sample(true, -0.01);
  ASSERT_EQ(output.state, robot_control::J1HomingState::StopBeforeReapproach);
  output = harness.sample(true);
  ASSERT_EQ(output.state, robot_control::J1HomingState::Reapproaching);

  harness.sample(false, 0.01);
  harness.sample(false, 0.01);
  output = harness.sample(false, 0.01);
  ASSERT_EQ(output.state, robot_control::J1HomingState::StopAtHome);
  output = harness.sample(false);
  EXPECT_EQ(output.state, robot_control::J1HomingState::Homed);
  EXPECT_TRUE(output.home_reference_captured);
}

TEST(J1HomingTest, FailsIfReferenceIsNeverDetected)
{
  HomingHarness harness;
  harness.config.max_total_travel_rad = 0.5;
  harness.homing = robot_control::J1Homing(harness.config);
  harness.homing.start(harness.now);
  harness.qualify_inactive_sensor();

  auto output = harness.sample(true, 0.1);
  EXPECT_EQ(output.state, robot_control::J1HomingState::Searching);
  output = harness.sample(true, 0.1);
  output = harness.sample(true, 0.1);
  output = harness.sample(true, 0.1);
  output = harness.sample(true, 0.1);

  EXPECT_EQ(output.state, robot_control::J1HomingState::Failed);
  EXPECT_EQ(output.failure, robot_control::J1HomingFailure::ReferenceNotFound);
  EXPECT_TRUE(output.request_controlled_stop);
}

TEST(J1HomingTest, FailsIfSensorRemainsActiveDuringBackoff)
{
  HomingHarness harness;
  harness.config.max_backoff_travel_rad = 0.15;
  harness.config.max_total_travel_rad = 2.0 * kJ1MaxTravelRad;
  harness.homing = robot_control::J1Homing(harness.config);
  harness.homing.start(harness.now);

  harness.sample(false);
  harness.sample(false);
  auto output = harness.sample(false);
  EXPECT_EQ(output.state, robot_control::J1HomingState::StopBeforeBackoff);
  output = harness.sample(false);
  EXPECT_EQ(output.state, robot_control::J1HomingState::BackingOff);

  harness.sample(false, -0.05);
  harness.sample(false, -0.05);
  output = harness.sample(false, -0.05);

  EXPECT_EQ(output.state, robot_control::J1HomingState::Failed);
  EXPECT_EQ(output.failure, robot_control::J1HomingFailure::SensorStuckActive);
}

TEST(J1HomingTest, IgnoresBriefNoisySensorTransitions)
{
  HomingHarness harness;
  harness.qualify_inactive_sensor();

  harness.sample(false);
  harness.sample(true);
  auto output = harness.sample(true);

  EXPECT_EQ(output.state, robot_control::J1HomingState::Searching);
  EXPECT_GT(output.requested_velocity_rad_s, 0.0);
}

TEST(J1HomingTest, TimesOutWithoutDeclaringHome)
{
  HomingHarness harness;
  const auto output = harness.homing.update(
    harness.now + std::chrono::seconds{21}, true, harness.encoder_angle, true, true, true);

  EXPECT_EQ(output.state, robot_control::J1HomingState::Failed);
  EXPECT_EQ(output.failure, robot_control::J1HomingFailure::Timeout);
  EXPECT_FALSE(output.home_reference_captured);
}

TEST(J1HomingTest, FailsWhenEncoderIsUnavailableOrInvalid)
{
  HomingHarness unavailable;
  auto output = unavailable.homing.update(
    unavailable.now + kSamplePeriod, true, unavailable.encoder_angle, false, true, true);
  EXPECT_EQ(output.failure, robot_control::J1HomingFailure::EncoderUnavailable);

  HomingHarness invalid_angle;
  output = invalid_angle.homing.update(
    invalid_angle.now + kSamplePeriod, true, kTwoPi, true, true, true);
  EXPECT_EQ(output.failure, robot_control::J1HomingFailure::EncoderOutOfRange);
}

TEST(J1HomingTest, FailsIfMotionIsInterruptedDuringHoming)
{
  HomingHarness harness;
  const auto output = harness.sample(true, 0.0, false);

  EXPECT_EQ(output.state, robot_control::J1HomingState::Failed);
  EXPECT_EQ(output.failure, robot_control::J1HomingFailure::MotionInterrupted);
  EXPECT_FALSE(output.home_reference_captured);
}

TEST(J1PositionTrackerTest, RequiresHomeAndEnforcesConfiguredSoftwareLimits)
{
  robot_control::J1PositionTracker tracker{0.2};

  EXPECT_FALSE(tracker.target_within_limits(0.0, -1.0, 1.0));
  ASSERT_TRUE(tracker.establish_home_reference(6.2));
  EXPECT_TRUE(tracker.target_within_limits(0.0, -1.0, 1.0));
  EXPECT_FALSE(tracker.target_within_limits(1.1, -1.0, 1.0));
  EXPECT_TRUE(tracker.update(0.1));
  EXPECT_NEAR(tracker.position_from_home_rad(), 0.1 + (kTwoPi - 6.2), 1e-12);
}

TEST(J1PositionTrackerTest, InvalidEncoderContinuityRequiresRehoming)
{
  robot_control::J1PositionTracker tracker{0.2};
  ASSERT_TRUE(tracker.establish_home_reference(1.0));

  EXPECT_FALSE(tracker.update(1.5));
  EXPECT_FALSE(tracker.has_home_reference());
  EXPECT_FALSE(tracker.target_within_limits(0.0, -1.0, 1.0));
}

TEST(J1PositionTrackerTest, TracksEncoderRolloverWithinJ1TravelLimits)
{
  robot_control::J1PositionTracker tracker{0.2};
  ASSERT_TRUE(tracker.establish_home_reference(6.2));

  const double minimum_rad = -kJ1MaxTravelRad;
  const double maximum_rad = kJ1MaxTravelRad;
  ASSERT_TRUE(tracker.update(0.1));
  EXPECT_NEAR(tracker.position_from_home_rad(), 0.1 + (kTwoPi - 6.2), 1e-12);
  EXPECT_TRUE(tracker.target_within_limits(
      tracker.position_from_home_rad(), minimum_rad, maximum_rad));
  EXPECT_FALSE(tracker.target_within_limits(
      maximum_rad + 0.01, minimum_rad, maximum_rad));

  ASSERT_TRUE(tracker.update(6.2));
  EXPECT_NEAR(tracker.position_from_home_rad(), 0.0, 1e-12);
}
