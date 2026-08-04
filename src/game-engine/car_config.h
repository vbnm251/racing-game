#ifndef RACING_CAR_TYPES_H
#define RACING_CAR_TYPES_H

#include <expected>
#include <string>
#include <toml++/toml.hpp>

#include "basic_types.h"
#include "core/movement_types.h"

namespace config {

struct car_physics_tuning {
  core::tuning::object_resistance_ability resistance_ability;
  core::tuning::object_drift_parameters drift_parameters;
  core::tuning::object_steering_damping steering_damping;
};

struct car_physics_config {
  float car_weight;
  engine::rectangle car_size;
  core::tuning::object_movement object_movement;
  car_physics_tuning tuning;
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

  static std::expected<car_config, engine::error_message> load(const toml::table& tbl);

  engine::vec4 get_car_offset(int car_number, int width, int height) const;
};

}  // namespace config

// grid positioning
enum class grid_position : uint8_t { FIRST, SECOND, THIRD, FOURTH };

#endif  // RACING_CAR_TYPES_H