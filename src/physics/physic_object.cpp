#include "physic_object.h"

#include <cmath>

#include "helpers.h"

namespace physics {

void update_position(const physic_object& physic_object, engine::position& pos, float dt) {
  const float angle_rad = math::deg_to_rad(pos.z());
  const float cos_angle = std::cos(angle_rad);
  const float sin_angle = std::sin(angle_rad);

  const engine::vec2 shift_vec = {
      (physic_object.forward_speed * cos_angle - physic_object.normal_speed * sin_angle) * dt,
      (physic_object.forward_speed * sin_angle + physic_object.normal_speed * cos_angle) * dt};

  math::shift(pos, shift_vec);
  math::rotate(pos, physic_object.angular_speed * dt);
}

void resistance(physic_object& obj, physics_object_resistance_params params, float dt) {
  obj.forward_speed = math::subtract(obj.forward_speed, params.forward_damp * dt);
  obj.angular_speed = math::subtract(obj.angular_speed, params.angular_damp * dt);
}

void collide(engine::position& first_pos, physic_object& first, engine::position& second_pos,
             physic_object& second, float coef) {
  // TODO: implement
}
void apply_forward_force(physic_object& obj, float force, float dt) {
  const float impulse = force * dt;
  apply_forward_impulse(obj, impulse);
}

void apply_normal_force(physic_object& obj, float force, float dt) {
  const float impulse = force * dt;
  apply_normal_impulse(obj, impulse);
}

void apply_torque(physic_object& obj, float torque, float moment_of_inertia, float dt) {
  const float impulse = torque * dt;
  apply_angular_impulse(obj, impulse, moment_of_inertia);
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

void apply_impulse_at_point(physic_object& obj, engine::vec2 impulse, engine::vec2 point,
                            engine::position pos, float moment_of_inertia) {
  engine::vec2 r = point - engine::vec2(pos.x(), pos.y());

  float angular_impulse = r.x() * impulse.y() - r.y() * impulse.x();
  apply_angular_impulse(obj, angular_impulse, moment_of_inertia);

  float angle_rad = math::deg_to_rad(pos.z());
  float cos_angle = std::cos(angle_rad);
  float sin_angle = std::sin(angle_rad);

  float forward_impulse = impulse.x() * cos_angle + impulse.y() * sin_angle;
  float normal_impulse = -impulse.x() * sin_angle + impulse.y() * cos_angle;

  apply_forward_impulse(obj, forward_impulse);
  apply_normal_impulse(obj, normal_impulse);
}

}  // namespace physics