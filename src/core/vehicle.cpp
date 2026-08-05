//
// Created by user on 05.08.2026.
//

#include "vehicle.h"

#include "helpers.h"

namespace core::vehicle {

void turn(physic_object& obj, float torque, vehicle_steering_damping params, float dt) {
  // turning ability sensitive to speed
  const float speed_factor = 1.0f / (1.0f + std::abs(obj.forward_speed) * params.steering_damping);
  const float angular_factor = 1.0f / (1.0f + std::abs(obj.angular_speed) * params.angular_damping);

  const float angular_acceleration = (torque / obj.weight) * speed_factor * angular_factor;
  obj.angular_speed += angular_acceleration * dt;
}

void brake(physic_object& obj, float braking_force, float dt) {
  const float deceleration = (braking_force / obj.weight) * dt;
  obj.forward_speed = apply_friction(obj.forward_speed, deceleration);
}

void accelerate(physic_object& obj, float acceleration_force, float dt) {
  const float acceleration = acceleration_force / obj.weight;
  obj.forward_speed += acceleration * dt;
}

void drift(physic_object& obj, float torque, vehicle_drift_params params, float dt) {
  const float slip = (torque / obj.weight) * obj.forward_speed * params.drift_slip_factor * dt;
  obj.normal_speed += slip;

  obj.forward_speed = apply_friction(obj.forward_speed, std::abs(slip) * params.drift_forward_loss);

  const float slide_intensity = 1.0f + std::abs(obj.normal_speed) * params.drift_oversteer_factor;
  obj.angular_speed += (torque / obj.weight) * slide_intensity * dt;
}

}  // namespace core::vehicle