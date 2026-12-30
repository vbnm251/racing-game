#include "physic_object.h"

#include <Eigen/Geometry>
#include <cmath>

#include "helpers.h"

namespace physics {

void update_position(physic_object& obj, engine::position& pos, float dt) {
  const engine::vec2 velocity{obj.forward_speed, obj.normal_speed};
  math::shift(pos, Eigen::Rotation2Df(pos.z()) * velocity * dt);

  const float delta = obj.angular_speed * dt;
  math::rotate(pos, delta);

  // express the same world velocity in the rotated body frame
  const engine::vec2 local = Eigen::Rotation2Df(-delta) * velocity;
  obj.forward_speed = local.x();
  obj.normal_speed = local.y();
}

void resistance(physic_object& obj, physics_object_resistance_params params, float dt) {
  obj.forward_speed = math::subtract(obj.forward_speed, params.forward_damp * dt);
  obj.angular_speed *= std::exp(-params.angular_damp * dt);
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

  const engine::vec2 local = Eigen::Rotation2Df(-pos.z()) * impulse;
  apply_forward_impulse(obj, local.x());
  apply_normal_impulse(obj, local.y());
}

}  // namespace physics