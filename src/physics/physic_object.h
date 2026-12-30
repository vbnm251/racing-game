#ifndef PHYSIC_OBJECT_H
#define PHYSIC_OBJECT_H

#include "basic_types.h"

namespace physics {
struct physic_object {
  float weight;
  float angular_speed;  // rad/s
  float forward_speed;  // m/s along the body
  float normal_speed;   // m/s to the right of the body
};

struct physics_object_resistance_params {
  float angular_damp;  // exponential decay rate in 1/s
  float forward_damp;  // deceleration in m/s^2
};

void update_position(physic_object& obj, engine::position& pos, float dt);

void resistance(physic_object& physic_object, physics_object_resistance_params resistance_params,
                float dt);

void collide(engine::position& first_pos, physic_object& first, engine::position& second_pos,
             physic_object& second, float coef);

void apply_forward_force(physic_object& obj, float force, float dt);

void apply_normal_force(physic_object& obj, float force, float dt);

void apply_torque(physic_object& obj, float torque, float moment_of_inertia, float dt);

void apply_forward_impulse(physic_object& obj, float impulse);

void apply_normal_impulse(physic_object& obj, float impulse);

void apply_angular_impulse(physic_object& obj, float angular_impulse, float moment_of_inertia);

// both impulse and point are in world coordinates
void apply_impulse_at_point(physic_object& obj, engine::vec2 impulse, engine::vec2 point,
                            engine::position pos, float moment_of_inertia);
}  // namespace physics
#endif  // PHYSIC_OBJECT_H