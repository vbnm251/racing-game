#ifndef RACING_VELOCITY_H
#define RACING_VELOCITY_H
#include "physic_object.h"

namespace core::vehicle {

struct vehicle_force_params {
  float acceleration_force;
  float brake_force;
  float steering_force;
};

struct vehicle_steering_damping {
  float steering_damping;
  float angular_damping;
};

struct vehicle_drift_params {
  float drift_slip_factor;
  float drift_forward_loss;
  float drift_oversteer_factor;
};

struct vehicle_params {
  vehicle_force_params force_params;
  vehicle_steering_damping steering_damping;
  vehicle_drift_params drift_params;
  physics_object_resistance_params resistance_params;
};

struct vehicle_control {
  float acceleration = 0.0f;  // from 0 to 1
  float brake = 0.0f;
  float steering = 0.0f;  // from -1 to 1
  bool drift_active = false;
};

void turn(physic_object& obj, float torque, vehicle_steering_damping params, float dt);

void brake(physic_object& obj, float braking_force, float dt);

void accelerate(physic_object& obj, float acceleration_force, float dt);

void drift(physic_object& obj, float torque, vehicle_drift_params params, float dt);

}  // namespace core::vehicle

#endif  // RACING_VELOCITY_H
