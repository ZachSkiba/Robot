#include "robot_control/j1_homing.hpp"

#include <cmath>

namespace robot_control
{
namespace
{

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 2.0 * kPi;
constexpr double kMaxJ1HomingTravelRad = 350.0 * kPi / 180.0;

double wrapped_delta(double current_rad, double previous_rad)
{
  double delta = current_rad - previous_rad;
  if (delta > kPi) {
    delta -= kTwoPi;
  } else if (delta < -kPi) {
    delta += kTwoPi;
  }
  return delta;
}

bool valid_encoder_angle(double angle_rad)
{
  return std::isfinite(angle_rad) && angle_rad >= 0.0 && angle_rad < kTwoPi;
}

bool reached_limit(double value, double limit)
{
  return value >= limit - 1e-12;
}

}  // namespace

J1Homing::J1Homing(const J1HomingConfig & config)
: config_(config)
{
}

void J1Homing::start(TimePoint now)
{
  state_ = J1HomingState::QualifyingSensor;
  failure_ = J1HomingFailure::None;
  started_at_ = now;
  encoder_initialized_ = false;
  previous_encoder_angle_rad_ = 0.0;
  total_travel_rad_ = 0.0;
  backoff_travel_rad_ = 0.0;
  clearance_travel_rad_ = 0.0;
  sensor_candidate_initialized_ = false;
  sensor_candidate_active_ = false;
  sensor_candidate_samples_ = 0;
  sensor_stable_initialized_ = false;
  sensor_stable_active_ = false;
  has_left_sensor_ = false;
  encoder_angle_at_home_rad_ = 0.0;
  home_reference_event_pending_ = false;

  if (!configuration_is_valid()) {
    fail(J1HomingFailure::InvalidConfiguration);
  }
}

J1HomingOutput J1Homing::update(
  TimePoint now,
  bool hall_electrical_level,
  double encoder_angle_rad,
  bool encoder_valid,
  bool motion_permitted,
  bool motion_stopped)
{
  if (state_ == J1HomingState::Idle || state_ == J1HomingState::Homed ||
    state_ == J1HomingState::Failed)
  {
    return make_output();
  }

  if (!motion_permitted) {
    fail(J1HomingFailure::MotionInterrupted);
    return make_output();
  }

  if (now - started_at_ >= config_.timeout) {
    fail(J1HomingFailure::Timeout);
    return make_output();
  }

  if (!encoder_valid) {
    fail(J1HomingFailure::EncoderUnavailable);
    return make_output();
  }
  if (!valid_encoder_angle(encoder_angle_rad)) {
    fail(J1HomingFailure::EncoderOutOfRange);
    return make_output();
  }

  double encoder_delta_rad = 0.0;
  if (!encoder_initialized_) {
    encoder_initialized_ = true;
  } else {
    encoder_delta_rad = wrapped_delta(encoder_angle_rad, previous_encoder_angle_rad_);
    if (std::abs(encoder_delta_rad) > config_.max_encoder_delta_per_sample_rad) {
      fail(J1HomingFailure::EncoderDiscontinuity);
      return make_output();
    }
    total_travel_rad_ += std::abs(encoder_delta_rad);
  }
  previous_encoder_angle_rad_ = encoder_angle_rad;

  const bool sensor_changed = update_sensor_filter(hall_electrical_level);

  switch (state_) {
    case J1HomingState::QualifyingSensor:
      if (sensor_stable_initialized_) {
        if (sensor_stable_active_) {
          enter_backoff();
          state_ = J1HomingState::StopBeforeBackoff;
        } else {
          state_ = J1HomingState::Searching;
        }
      }
      break;

    case J1HomingState::Searching:
      if (sensor_changed && sensor_stable_active_) {
        enter_backoff();
        state_ = J1HomingState::StopBeforeBackoff;
      } else if (reached_limit(total_travel_rad_, config_.max_total_travel_rad)) {
        fail(J1HomingFailure::ReferenceNotFound);
      }
      break;

    case J1HomingState::StopBeforeBackoff:
      if (motion_stopped) {
        state_ = J1HomingState::BackingOff;
      }
      break;

    case J1HomingState::BackingOff:
      backoff_travel_rad_ += std::abs(encoder_delta_rad);
      if (sensor_changed && !sensor_stable_active_) {
        has_left_sensor_ = true;
        clearance_travel_rad_ = 0.0;
      } else if (has_left_sensor_) {
        clearance_travel_rad_ += std::abs(encoder_delta_rad);
      }

      if (has_left_sensor_ &&
        reached_limit(clearance_travel_rad_, config_.backoff_clearance_rad))
      {
        state_ = J1HomingState::StopBeforeReapproach;
      } else if (reached_limit(backoff_travel_rad_, config_.max_backoff_travel_rad)) {
        fail(sensor_stable_active_ ?
          J1HomingFailure::SensorStuckActive : J1HomingFailure::BackoffTravelExceeded);
      } else if (reached_limit(total_travel_rad_, config_.max_total_travel_rad)) {
        fail(J1HomingFailure::ReferenceNotFound);
      }
      break;

    case J1HomingState::StopBeforeReapproach:
      if (motion_stopped) {
        state_ = J1HomingState::Reapproaching;
      }
      break;

    case J1HomingState::Reapproaching:
      if (sensor_changed && sensor_stable_active_) {
        encoder_angle_at_home_rad_ = encoder_angle_rad;
        state_ = J1HomingState::StopAtHome;
      } else if (reached_limit(total_travel_rad_, config_.max_total_travel_rad)) {
        fail(J1HomingFailure::ReferenceNotFound);
      }
      break;

    case J1HomingState::StopAtHome:
      if (motion_stopped) {
        state_ = J1HomingState::Homed;
        home_reference_event_pending_ = true;
      }
      break;

    case J1HomingState::Idle:
    case J1HomingState::Homed:
    case J1HomingState::Failed:
      break;
  }

  return make_output();
}

bool J1Homing::configuration_is_valid() const
{
  return config_.hall_active_polarity != J1HallPolarity::Unconfigured &&
         (config_.search_direction == -1 || config_.search_direction == 1) &&
         std::isfinite(config_.search_speed_rad_s) &&
         config_.search_speed_rad_s > 0.0 &&
         std::isfinite(config_.approach_speed_rad_s) &&
         config_.approach_speed_rad_s > 0.0 &&
         config_.approach_speed_rad_s <= config_.search_speed_rad_s &&
         std::isfinite(config_.backoff_clearance_rad) &&
         config_.backoff_clearance_rad > 0.0 &&
         std::isfinite(config_.max_backoff_travel_rad) &&
         config_.max_backoff_travel_rad > config_.backoff_clearance_rad &&
         std::isfinite(config_.max_total_travel_rad) &&
         config_.max_total_travel_rad >= config_.max_backoff_travel_rad &&
         config_.max_total_travel_rad <= kMaxJ1HomingTravelRad &&
         std::isfinite(config_.max_encoder_delta_per_sample_rad) &&
         config_.max_encoder_delta_per_sample_rad > 0.0 &&
         config_.max_encoder_delta_per_sample_rad <= kPi &&
         config_.stable_samples >= 2 &&
         config_.timeout.count() > 0;
}

bool J1Homing::update_sensor_filter(bool hall_electrical_level)
{
  const bool sensor_active =
    config_.hall_active_polarity == J1HallPolarity::ActiveHigh ?
    hall_electrical_level : !hall_electrical_level;

  if (!sensor_candidate_initialized_ || sensor_active != sensor_candidate_active_) {
    sensor_candidate_initialized_ = true;
    sensor_candidate_active_ = sensor_active;
    sensor_candidate_samples_ = 1;
  } else if (sensor_candidate_samples_ < config_.stable_samples) {
    ++sensor_candidate_samples_;
  }

  if (sensor_candidate_samples_ < config_.stable_samples) {
    return false;
  }

  if (!sensor_stable_initialized_) {
    sensor_stable_initialized_ = true;
    sensor_stable_active_ = sensor_candidate_active_;
    return true;
  }

  if (sensor_candidate_active_ != sensor_stable_active_) {
    sensor_stable_active_ = sensor_candidate_active_;
    return true;
  }

  return false;
}

void J1Homing::fail(J1HomingFailure failure)
{
  state_ = J1HomingState::Failed;
  failure_ = failure;
  home_reference_event_pending_ = false;
}

void J1Homing::enter_backoff()
{
  backoff_travel_rad_ = 0.0;
  clearance_travel_rad_ = 0.0;
  has_left_sensor_ = false;
}

J1HomingOutput J1Homing::make_output()
{
  J1HomingOutput output;
  output.state = state_;
  output.failure = failure_;
  output.encoder_angle_at_home_rad = encoder_angle_at_home_rad_;
  output.home_reference_captured = home_reference_event_pending_;
  home_reference_event_pending_ = false;

  switch (state_) {
    case J1HomingState::Searching:
      output.requested_velocity_rad_s =
        config_.search_direction * config_.search_speed_rad_s;
      break;
    case J1HomingState::BackingOff:
      output.requested_velocity_rad_s =
        -config_.search_direction * config_.search_speed_rad_s;
      break;
    case J1HomingState::Reapproaching:
      output.requested_velocity_rad_s =
        config_.search_direction * config_.approach_speed_rad_s;
      break;
    case J1HomingState::Idle:
    case J1HomingState::QualifyingSensor:
    case J1HomingState::StopBeforeBackoff:
    case J1HomingState::StopBeforeReapproach:
    case J1HomingState::StopAtHome:
    case J1HomingState::Homed:
    case J1HomingState::Failed:
      output.request_controlled_stop = true;
      break;
  }

  return output;
}

J1PositionTracker::J1PositionTracker(double max_encoder_delta_per_sample_rad)
: max_encoder_delta_per_sample_rad_(max_encoder_delta_per_sample_rad)
{
}

bool J1PositionTracker::establish_home_reference(double encoder_angle_rad)
{
  if (!encoder_angle_is_valid(encoder_angle_rad)) {
    invalidate();
    return false;
  }

  previous_encoder_angle_rad_ = encoder_angle_rad;
  position_from_home_rad_ = 0.0;
  has_reference_ = true;
  return true;
}

bool J1PositionTracker::update(double encoder_angle_rad)
{
  if (!has_reference_ || !encoder_angle_is_valid(encoder_angle_rad)) {
    invalidate();
    return false;
  }

  const double delta_rad = wrapped_delta(encoder_angle_rad, previous_encoder_angle_rad_);
  if (std::abs(delta_rad) > max_encoder_delta_per_sample_rad_) {
    invalidate();
    return false;
  }

  position_from_home_rad_ += delta_rad;
  previous_encoder_angle_rad_ = encoder_angle_rad;
  return true;
}

bool J1PositionTracker::target_within_limits(
  double target_rad, double minimum_rad, double maximum_rad) const
{
  return has_reference_ && std::isfinite(target_rad) &&
         std::isfinite(minimum_rad) && std::isfinite(maximum_rad) &&
         minimum_rad < maximum_rad &&
         target_rad >= minimum_rad && target_rad <= maximum_rad;
}

void J1PositionTracker::invalidate()
{
  has_reference_ = false;
  position_from_home_rad_ = 0.0;
}

bool J1PositionTracker::has_home_reference() const
{
  return has_reference_;
}

double J1PositionTracker::position_from_home_rad() const
{
  return position_from_home_rad_;
}

bool J1PositionTracker::encoder_angle_is_valid(double angle_rad) const
{
  return valid_encoder_angle(angle_rad) &&
         std::isfinite(max_encoder_delta_per_sample_rad_) &&
         max_encoder_delta_per_sample_rad_ > 0.0 &&
         max_encoder_delta_per_sample_rad_ <= kPi;
}

}  // namespace robot_control
