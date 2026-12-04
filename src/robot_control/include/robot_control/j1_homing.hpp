#ifndef ROBOT_CONTROL__J1_HOMING_HPP_
#define ROBOT_CONTROL__J1_HOMING_HPP_

#include <chrono>
#include <cstddef>

namespace robot_control
{

enum class J1HallPolarity
{
  Unconfigured,
  ActiveLow,
  ActiveHigh
};

enum class J1HomingState
{
  Idle,
  QualifyingSensor,
  Searching,
  StopBeforeBackoff,
  BackingOff,
  StopBeforeReapproach,
  Reapproaching,
  StopAtHome,
  Homed,
  Failed
};

enum class J1HomingFailure
{
  None,
  InvalidConfiguration,
  EncoderUnavailable,
  EncoderOutOfRange,
  EncoderDiscontinuity,
  ReferenceNotFound,
  SensorStuckActive,
  BackoffTravelExceeded,
  Timeout,
  MotionInterrupted
};

struct J1HomingConfig
{
  J1HallPolarity hall_active_polarity{J1HallPolarity::Unconfigured};
  int search_direction{0};
  double search_speed_rad_s{0.0};
  double approach_speed_rad_s{0.0};
  double backoff_clearance_rad{0.0};
  double max_backoff_travel_rad{0.0};
  double max_total_travel_rad{0.0};
  double max_encoder_delta_per_sample_rad{0.0};
  std::size_t stable_samples{0};
  std::chrono::milliseconds timeout{0};
};

struct J1HomingOutput
{
  J1HomingState state{J1HomingState::Idle};
  J1HomingFailure failure{J1HomingFailure::None};
  double requested_velocity_rad_s{0.0};
  bool request_controlled_stop{false};
  bool home_reference_captured{false};
  double encoder_angle_at_home_rad{0.0};
};

class J1Homing
{
public:
  using Clock = std::chrono::steady_clock;
  using TimePoint = Clock::time_point;

  explicit J1Homing(const J1HomingConfig & config);

  void start(TimePoint now);
  J1HomingOutput update(
    TimePoint now,
    bool hall_electrical_level,
    double encoder_angle_rad,
    bool encoder_valid,
    bool motion_permitted,
    bool motion_stopped);

private:
  bool configuration_is_valid() const;
  bool update_sensor_filter(bool hall_electrical_level);
  void fail(J1HomingFailure failure);
  void enter_backoff();
  J1HomingOutput make_output();

  J1HomingConfig config_;
  J1HomingState state_{J1HomingState::Idle};
  J1HomingFailure failure_{J1HomingFailure::None};
  TimePoint started_at_{};
  bool encoder_initialized_{false};
  double previous_encoder_angle_rad_{0.0};
  double total_travel_rad_{0.0};
  double backoff_travel_rad_{0.0};
  double clearance_travel_rad_{0.0};
  bool sensor_candidate_initialized_{false};
  bool sensor_candidate_active_{false};
  std::size_t sensor_candidate_samples_{0};
  bool sensor_stable_initialized_{false};
  bool sensor_stable_active_{false};
  bool has_left_sensor_{false};
  double encoder_angle_at_home_rad_{0.0};
  bool home_reference_event_pending_{false};
};

class J1PositionTracker
{
public:
  explicit J1PositionTracker(double max_encoder_delta_per_sample_rad);

  bool establish_home_reference(double encoder_angle_rad);
  bool update(double encoder_angle_rad);
  bool target_within_limits(
    double target_rad, double minimum_rad, double maximum_rad) const;
  void invalidate();

  bool has_home_reference() const;
  double position_from_home_rad() const;

private:
  bool encoder_angle_is_valid(double angle_rad) const;

  double max_encoder_delta_per_sample_rad_;
  bool has_reference_{false};
  double previous_encoder_angle_rad_{0.0};
  double position_from_home_rad_{0.0};
};

}  // namespace robot_control

#endif  // ROBOT_CONTROL__J1_HOMING_HPP_
