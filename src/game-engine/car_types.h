#ifndef RACING_CAR_TYPES_H
#define RACING_CAR_TYPES_H

#include <string>

#include "basic_types.h"

// car config
struct car_physics_config {
  float car_weight;
  engine::rectangle car_size;
  float default_car_rotation;
};

struct car_sprite_config {
  std::string texture;
  int total_cars;
  engine::vec2 sprite_size;
  int default_car;
};

struct car_config {
  std::string default_car_texture;
  float default_texture_rotation;
  car_sprite_config sprite_config;
  car_physics_config physics;
};

// grid positioning
enum class grid_position : uint8_t { FIRST, SECOND, THIRD, FOURTH };

#endif  // RACING_CAR_TYPES_H