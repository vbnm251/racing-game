#ifndef RACING_VELOCITY_H
#define RACING_VELOCITY_H
#include "physic_object.h"

namespace core::vehicle {

struct vehicle_force_params {
  float acceleration_force;
  float brake_force;
  float max_wheel_angle;
};

struct vehicle_cornering_params {
  float cornering_stiffness;
  float angular_damping;
};

struct vehicle_drift_params {
  float drift_grip_multiplier;
};

struct vehicle_params {
  vehicle_force_params force_params;
  vehicle_cornering_params cornering_params;
  vehicle_drift_params drift_params;
  physics_object_resistance_params resistance_params;
};

struct vehicle_control {
  float acceleration = 0.0f;  // from 0 to 1
  float brake = 0.0f;
  float steering = 0.0f;  // from -1 to 1
  bool drift_active = false;
};

void turn(physic_object& obj, const engine::rectangle& car_size, float steering_input, float max_wheel_angle, float grip, float cornering_stiffness, float dt);

void brake(physic_object& obj, float braking_force, float dt);

void accelerate(physic_object& obj, float acceleration_force, float dt);

}  // namespace core::vehicle

#endif  // RACING_VELOCITY_H
