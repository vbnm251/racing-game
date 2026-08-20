#ifndef RACING_VELOCITY_H
#define RACING_VELOCITY_H
#include "physic_object.h"

namespace physics::vehicle {

struct vehicle_speed_params {
  float acceleration_force;
  float brake_force;
  float max_wheel_angle;
  float grip;
  float cornering_stiffness;
};

struct vehicle_params {
  vehicle_speed_params force_params;
  float drift_grip_factor;
  physics_object_resistance_params damping_params;
};

struct vehicle_grip {
  float front_grip;
  float rear_grip;
};

struct vehicle_control {
  float acceleration = 0.0f;  // from 0 to 1
  float brake = 0.0f;
  float steering = 0.0f;  // from -1 to 1
  bool drift_active = false;
};

void turn(physic_object& obj, engine::rectangle rect, float angle, vehicle_grip grip,
          float cornering_stiffness, float dt);

void brake(physic_object& obj, float braking_force, float dt);

void accelerate(physic_object& obj, float acceleration_force, float dt);

}  // namespace physics::vehicle

#endif  // RACING_VELOCITY_H
