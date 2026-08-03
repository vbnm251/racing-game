#ifndef PHYSIC_OBJECT_H
#define PHYSIC_OBJECT_H

#include "basic_types.h"

namespace core {
struct physic_object {
  float weight;
  float angular_speed;
  float forward_speed;
  float normal_speed;
};

struct physic_object_control {
  float acceleration = 0.0f;  // from 0 to 1
  float brake = 0.0f;
  float steering = 0.0f;  // from -1 to 1
  bool drift_active = false;
};

void update_position(const physic_object& physic_object, engine::position& pos, float dt);

void resistance(physic_object& physic_object, float dt);

void collide(engine::position& first_pos, physic_object& first, engine::position& second_pos,
             physic_object& second, float coef);

void turn(physic_object& obj, float torque, float dt);

void brake(physic_object& obj, float force, float dt);

void accelerate(physic_object& obj, float force, float dt);

void drift(physic_object& obj, float torque, float dt);
}  // namespace core
#endif  // PHYSIC_OBJECT_H