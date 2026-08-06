#ifndef RACING_CAR_TYPES_H
#define RACING_CAR_TYPES_H

#include <expected>
#include <string>
#include <toml++/toml.hpp>

#include "basic_types.h"
#include "core/vehicle.h"

namespace config {

static constexpr float METERS_PIXELS_FACTOR = 40.0f;

struct car_physics_config {
  float car_weight;
  engine::rectangle car_size;
  core::vehicle::vehicle_params vehicle_params;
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

namespace engine {

inline float meters_to_pixels(float meter) { return meter * config::METERS_PIXELS_FACTOR; }

inline rectangle meters_to_pixels(rectangle size) {
  return {meters_to_pixels(size.w), meters_to_pixels(size.h)};
}
}  // namespace engine

// grid positioning
enum class grid_position : uint8_t { FIRST, SECOND, THIRD, FOURTH };

#endif  // RACING_CAR_TYPES_H