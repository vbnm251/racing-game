#include "physic_object.h"

#include <cmath>

#include "helpers.h"

namespace core {
namespace tuning {
// Speed sensitive turning
static constexpr float TURN_SPEED_DAMPING = 0.002f;
static constexpr float TURN_ANGULAR_DAMPING = 0.05f;

// Drift settings
static constexpr float DRIFT_SLIP_FACTOR = 0.003f;
static constexpr float DRIFT_FORWARD_LOSS = 0.4f;
static constexpr float DRIFT_OVERSTEER_FACTOR = 0.01f;

// Resistence
static constexpr float LATERAL_GRIP = 80.0f;
static constexpr float ANGULAR_DRAG = 0.9f;
static constexpr float FORWARD_DRAG = 15.0f;
}  // namespace tuning

static float apply_friction(float current_velocity, float friction_amount) {
  if (std::abs(current_velocity) <= friction_amount) {
    return 0.0f;
  }
  return std::copysign(std::abs(current_velocity) - friction_amount, current_velocity);
}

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

void resistance(physic_object& obj, float dt) {
  obj.forward_speed = apply_friction(obj.forward_speed, tuning::FORWARD_DRAG * dt);
  obj.normal_speed = apply_friction(obj.normal_speed, tuning::LATERAL_GRIP * dt);
  obj.angular_speed = apply_friction(obj.angular_speed, tuning::ANGULAR_DRAG * dt);
}

void collide(engine::position& first_pos, physic_object& first, engine::position& second_pos,
             physic_object& second, float coef) {
  // TODO: implement
}

void turn(physic_object& obj, float torque, float dt) {
  // turning ability sensitive to speed
  const float speed_factor =
      1.0f / (1.0f + std::abs(obj.forward_speed) * tuning::TURN_SPEED_DAMPING);
  const float angular_factor =
      1.0f / (1.0f + std::abs(obj.angular_speed) * tuning::TURN_ANGULAR_DAMPING);

  const float angular_acceleration = (torque / obj.weight) * speed_factor * angular_factor;
  obj.angular_speed += angular_acceleration * dt;
}

void brake(physic_object& obj, float force, float dt) {
  const float deceleration = (force / obj.weight) * dt;
  obj.forward_speed = apply_friction(obj.forward_speed, deceleration);
}

void accelerate(physic_object& obj, float force, float dt) {
  const float acceleration = force / obj.weight;
  obj.forward_speed += acceleration * dt;
}

void drift(physic_object& obj, float torque, float dt) {
  const float slip = (torque / obj.weight) * obj.forward_speed * tuning::DRIFT_SLIP_FACTOR * dt;
  obj.normal_speed += slip;

  obj.forward_speed =
      apply_friction(obj.forward_speed, std::abs(slip) * tuning::DRIFT_FORWARD_LOSS);

  const float slide_intensity = 1.0f + std::abs(obj.normal_speed) * tuning::DRIFT_OVERSTEER_FACTOR;
  obj.angular_speed += (torque / obj.weight) * slide_intensity * dt;
}
}  // namespace core