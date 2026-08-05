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

struct physics_object_resistance_params {
  float lateral_grip;
  float angular_drag;
  float forward_drag;
};

void update_position(const physic_object& physic_object, engine::position& pos, float dt);

void resistance(physic_object& physic_object, physics_object_resistance_params resistance_params,
                float dt);

void collide(engine::position& first_pos, physic_object& first, engine::position& second_pos,
             physic_object& second, float coef);
}  // namespace core
#endif  // PHYSIC_OBJECT_H