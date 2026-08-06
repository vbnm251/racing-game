#include "physic_object.h"

#include <cmath>
#include <iostream>

#include "helpers.h"

namespace core {

void update_position(const physic_object& physic_object, engine::position& pos, float dt) {
  const float angle_rad = core::deg_to_rad(pos.z());
  const float cos_angle = std::cos(angle_rad);
  const float sin_angle = std::sin(angle_rad);

  const engine::vec2 shift_vec = {
      (physic_object.forward_speed * cos_angle - physic_object.normal_speed * sin_angle) * dt,
      (physic_object.forward_speed * sin_angle + physic_object.normal_speed * cos_angle) * dt};

  shift(pos, shift_vec);
  rotate(pos, physic_object.angular_speed * dt);
}

void resistance(physic_object& obj, physics_object_resistance_params params, float dt) {
  obj.forward_speed = apply_friction(obj.forward_speed, params.forward_drag * dt);
  obj.normal_speed = apply_friction(obj.normal_speed, params.lateral_grip * dt);
  obj.angular_speed = apply_friction(obj.angular_speed, params.angular_drag * dt);
}

void collide(engine::position& first_pos, physic_object& first, engine::position& second_pos,
             physic_object& second, float coef) {
  // TODO: implement
}
void apply_forward_force(physic_object& obj, float force, float dt) {
  obj.forward_speed += (force / obj.weight) * dt;
}

void apply_normal_force(physic_object& obj, float force, float dt) {
  obj.normal_speed += (force / obj.weight) * dt;
}

void apply_torque(physic_object& obj, float torque, float moment_of_inertia, float dt) {
  obj.angular_speed += (torque / moment_of_inertia) * dt;
}

void apply_forward_impulse(physic_object& obj, float impulse) {
  obj.forward_speed += (impulse / obj.weight);
}

void apply_normal_impulse(physic_object& obj, float impulse) {
  obj.normal_speed += (impulse / obj.weight);
}

void apply_angular_impulse(physic_object& obj, float angular_impulse, float moment_of_inertia) {
  obj.angular_speed += (angular_impulse / moment_of_inertia);
}

}  // namespace core