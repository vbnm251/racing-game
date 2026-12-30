#include "vehicle.h"

#include <algorithm>
#include <cmath>

#include "helpers.h"

namespace physics::vehicle {
namespace {

void apply_axle_impulse(physic_object& obj, float offset, float angle, float inertia, float grip,
                        float stiffness, float dt) {
  const float sin_angle = std::sin(angle);
  const float cos_angle = std::cos(angle);
  const float normal_speed = obj.normal_speed + offset * obj.angular_speed;

  // project the contact velocity onto the wheel axes
  const float along = obj.forward_speed * cos_angle + normal_speed * sin_angle;
  const float across = normal_speed * cos_angle - obj.forward_speed * sin_angle;
  if (across == 0.0f) {
    return;
  }

  // stop lateral slip without reversing it, even at walking speed
  const float arm = offset * cos_angle;
  const float inverse_mass = 1.0f / obj.weight + arm * arm / inertia;
  const float stop_impulse = std::abs(across) / inverse_mass;
  const float grip_limit = grip * obj.weight * 0.5f * 9.81f * dt;
  const float limit = std::min(stop_impulse, grip_limit);
  const float slip = std::atan2(across, std::abs(along));
  const float impulse = std::clamp(-stiffness * slip * dt, -limit, limit);

  apply_forward_impulse(obj, -impulse * sin_angle);
  apply_normal_impulse(obj, impulse * cos_angle);
  apply_angular_impulse(obj, impulse * arm, inertia);
}

}  // namespace

void apply_control(physic_object& obj, engine::rectangle size, const vehicle_control& control,
                   const vehicle_speed_params& params, float dt) {
  accelerate(obj, params.acceleration_force * control.acceleration, dt);
  brake(obj, params.brake_force * control.brake, dt);
  const float rear_grip = params.grip * (control.drift_active ? params.drift_grip_factor : 1.0f);
  turn(obj, size, params.max_wheel_angle * control.steering,
       {.front_grip = params.grip, .rear_grip = rear_grip}, params.cornering_stiffness, dt);
}

void turn(physic_object& obj, engine::rectangle rect, float angle, vehicle_grip grip,
          float cornering_stiffness, float dt) {
  const float offset = rect.h * 0.5f;
  const float inertia = math::moment_of_inertia(rect, obj.weight);
  apply_axle_impulse(obj, offset, angle, inertia, grip.front_grip, cornering_stiffness, dt);
  apply_axle_impulse(obj, -offset, 0.0f, inertia, grip.rear_grip, cornering_stiffness, dt);
}

void brake(physic_object& obj, float braking_force, float dt) {
  float delta_v = (braking_force * dt) / obj.weight;
  obj.forward_speed = math::subtract(obj.forward_speed, delta_v);
}

void accelerate(physic_object& obj, float acceleration_force, float dt) {
  apply_forward_force(obj, acceleration_force, dt);
}

}  // namespace physics::vehicle