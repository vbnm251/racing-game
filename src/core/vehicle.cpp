//
// Created by user on 05.08.2026.
//

#include "vehicle.h"

#include "helpers.h"

namespace core::vehicle {

void turn(physic_object& obj, const engine::rectangle& car_size, float steering_input, float max_wheel_angle, float grip, float cornering_stiffness, float dt) {
  float front_axle_offset = car_size.h / 2.0f;
  float moment_of_inertia = (obj.weight / 12.0f) * (car_size.w * car_size.w + car_size.h * car_size.h);

  float wheel_angle = steering_input * max_wheel_angle;

  float front_lateral_velocity = obj.normal_speed + (obj.angular_speed * front_axle_offset);
  float safe_forward_speed = std::max(std::abs(obj.forward_speed), 0.1f);
  
  float slip_angle = std::atan2(front_lateral_velocity, safe_forward_speed) - wheel_angle;
  
  float front_lateral_force = -cornering_stiffness * slip_angle;
  float max_grip_force = grip * (obj.weight / 2.0f);
  
  front_lateral_force = std::clamp(front_lateral_force, -max_grip_force, max_grip_force);
  
  float torque = front_lateral_force * front_axle_offset;
  
  apply_torque(obj, torque, moment_of_inertia, dt);
}

void brake(physic_object& obj, float braking_force, float dt) {
  const float deceleration = (braking_force / obj.weight) * dt;
  obj.forward_speed = apply_friction(obj.forward_speed, deceleration);
}

void accelerate(physic_object& obj, float acceleration_force, float dt) {
  const float acceleration = acceleration_force / obj.weight;
  obj.forward_speed += acceleration * dt;
}



}  // namespace core::vehicle