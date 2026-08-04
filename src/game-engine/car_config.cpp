#include "car_config.h"

#include "logging_system.h"

namespace config {

// todo: fix on missing
std::expected<car_config, engine::error_message> car_config::load(const toml::table& tbl) {
  car_config config;
  config.default_car_texture = tbl["default_car_texture"].value_or<std::string>("");
  config.default_texture_rotation = tbl["default_texture_rotation"].value_or<float>(0.0f);

  if (auto sprites = tbl["sprites"].as_table()) {
    config.sprite_config.texture = sprites->get("path")->value_or<std::string>("");
    config.sprite_config.total_cars = sprites->get("total_cars")->value_or<int>(0);
    if (auto sprite_size = sprites->get("sprite_size")->as_array()) {
      config.sprite_config.sprite_size = {sprite_size->get(0)->value_or<float>(0.0f),
                                          sprite_size->get(1)->value_or<float>(0.0f)};
    }
    config.sprite_config.default_car = sprites->get("player_car")->value_or<int>(0);
  } else {
    return std::unexpected("missing table 'sprites'");
  }

  if (auto physics = tbl["physics"].as_table()) {
    config.physics.car_weight = physics->get("car_weight")->value_or<float>(0.0f);
    if (const auto car_size = physics->get("car_size")->as_array()) {
      config.physics.car_size = {.w = car_size->get(0)->value_or<float>(0.0f),
                                 .h = car_size->get(1)->value_or<float>(0.0f)};
    }
    config.physics.object_movement.acceleration_force =
        physics->get("acceleration_force")->value_or<float>(0.0f);
    config.physics.object_movement.brake_force = physics->get("brake_force")->value_or<float>(0.0f);
    config.physics.object_movement.steering_force =
        physics->get("steering_ability")->value_or<float>(0.0f);

    if (auto tuning = physics->get("tuning")->as_table()) {
      config.physics.tuning.steering_damping.steering_damping =
          tuning->get("steering_damping")->value_or<float>(0.0f);
      config.physics.tuning.steering_damping.angular_damping =
          tuning->get("angular_damping")->value_or<float>(0.0f);
      config.physics.tuning.drift_parameters.drift_slip_factor =
          tuning->get("drift_slip_factor")->value_or<float>(0.0f);
      config.physics.tuning.drift_parameters.drift_forward_loss =
          tuning->get("drift_forward_loss")->value_or<float>(0.0f);
      config.physics.tuning.drift_parameters.drift_oversteer_factor =
          tuning->get("drift_oversteer_factor")->value_or<float>(0.0f);
      config.physics.tuning.resistance_ability.lateral_grip =
          tuning->get("lateral_grip")->value_or<float>(0.0f);
      config.physics.tuning.resistance_ability.angular_drag =
          tuning->get("angular_drag")->value_or<float>(0.0f);
      config.physics.tuning.resistance_ability.forward_drag =
          tuning->get("forward_drag")->value_or<float>(0.0f);
    } else {
      return std::unexpected("missing table 'physics.tuning'");
    }
  } else {
    return std::unexpected("missing table 'physics");
  }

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