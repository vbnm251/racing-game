#include "car_config.h"

#include <toml++/toml.hpp>

#include "logging_system.h"

namespace config {

std::expected<car_config, engine::error_message> car_config::load(const std::string& toml_str) {
  auto parse_result = toml::parse(toml_str);
  if (!parse_result) {
    return std::unexpected(std::string(parse_result.error().description()));
  }

  const auto& tbl = parse_result.table();
  car_config config;

  config.default_car_texture = tbl["default_car_texture"].value_or<std::string>("");
  config.default_texture_rotation = tbl["default_texture_rotation"].value_or<float>(0.0f);

  if (!tbl["sprites"].is_table()) return std::unexpected("missing table 'sprites'");
  if (!tbl["physics"].is_table()) return std::unexpected("missing table 'physics'");

  config.sprite_config.texture = tbl["sprites"]["path"].value_or<std::string>("");
  config.sprite_config.total_cars = tbl["sprites"]["total_cars"].value_or<int>(0);
  config.sprite_config.default_car = tbl["sprites"]["player_car"].value_or<int>(0);

  if (auto sprite_size = tbl["sprites"]["sprite_size"].as_array()) {
    config.sprite_config.sprite_size = {sprite_size->get(0)->value_or<float>(0.0f),
                                        sprite_size->get(1)->value_or<float>(0.0f)};
  } else {
    return std::unexpected("missing 'sprite size' in table 'sprites'");
  }

  config.physics.car_weight = tbl["physics"]["car_weight"].value_or<float>(0.0f);

  if (auto car_size = tbl["physics"]["car_size"].as_array()) {
    config.physics.car_size = {.w = car_size->get(0)->value_or<float>(0.0f),
                               .h = car_size->get(1)->value_or<float>(0.0f)};
  } else {
    return std::unexpected("missing 'car_size' in table 'physics'");
  }

  config.physics.vehicle_params.force_params.acceleration_force =
      tbl["physics"]["acceleration_force"].value_or<float>(0.0f);
  config.physics.vehicle_params.force_params.brake_force =
      tbl["physics"]["brake_force"].value_or<float>(0.0f);
  config.physics.vehicle_params.force_params.max_wheel_angle =
      tbl["physics"]["max_wheel_angle"].value_or<float>(0.0f);

  config.physics.vehicle_params.force_params.cornering_stiffness =
      tbl["physics"]["cornering_stiffness"].value_or<float>(0.0f);
  config.physics.vehicle_params.force_params.grip = tbl["physics"]["grip"].value_or<float>(0.0f);

  config.physics.vehicle_params.force_params.drift_grip_factor =
      tbl["physics"]["drift_grip_factor"].value_or<float>(0.0f);

  config.physics.vehicle_params.damping_params.angular_damp =
      tbl["physics"]["angular_damp"].value_or<float>(0.0f);
  config.physics.vehicle_params.damping_params.forward_damp =
      tbl["physics"]["forward_damp"].value_or<float>(0.0f);

  return config;
}
engine::vec4 car_config::get_car_offset(int car_number, int width, int height) const {
  assert(car_number >= 0 && car_number < sprite_config.total_cars);

  const float w = sprite_config.sprite_size.x();
  const float h = sprite_config.sprite_size.y();

  const int cars_in_row = (width) / static_cast<int>(w);

  const float x_offset = static_cast<float>(car_number % cars_in_row) * w;
  const float y_offset = (car_number / cars_in_row) * h;

  return {x_offset, y_offset, w, h};
}
}  // namespace config