#include "vehicle.h"

#include "helpers.h"

namespace physics::vehicle {

void turn(physic_object& obj, engine::rectangle rect, float angle, vehicle_grip grip,
          float cornering_stiffness, float dt) {
  const float l_f = rect.h / 2;
  const float l_r = rect.h / 2;
  const float moment_inertia = math::moment_of_inertia(rect, obj.weight);

  const float safe_v_long = std::max(std::abs(obj.forward_speed), 0.1f);

  const float max_imp_front = grip.front_grip * (obj.weight * 0.5f) * 9.81f * dt;
  const float max_imp_rear = grip.rear_grip * (obj.weight * 0.5f) * 9.81f * dt;

  const float impulse_front = std::clamp(
      -cornering_stiffness *
          (std::atan2(obj.normal_speed + (obj.angular_speed * l_f), safe_v_long) - angle) * dt,
      -max_imp_front, max_imp_front);

  const float impulse_rear =
      std::clamp(-cornering_stiffness *
                     std::atan2(obj.normal_speed - (obj.angular_speed * l_r), safe_v_long) * dt,
                 -max_imp_rear, max_imp_rear);

  const float cos_angle = std::cos(angle);
  const float sin_angle = std::sin(angle);
  const float front_normal_proj = impulse_front * cos_angle;

  apply_forward_impulse(obj, -impulse_front * sin_angle);
  apply_normal_impulse(obj, front_normal_proj + impulse_rear);

  apply_angular_impulse(obj, (front_normal_proj * l_f) - (impulse_rear * l_r), moment_inertia);
}

void brake(physic_object& obj, float braking_force, float dt) {
  float delta_v = (braking_force * dt) / obj.weight;
  obj.forward_speed = math::subtract(obj.forward_speed, delta_v);
}

void accelerate(physic_object& obj, float acceleration_force, float dt) {
  apply_forward_force(obj, acceleration_force, dt);
}

}  // namespace physics::vehicle