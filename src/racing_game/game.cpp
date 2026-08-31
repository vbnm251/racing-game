#include "game.h"

#include <quill/Frontend.h>
#include <quill/LogMacros.h>

#include "input/keycodes.h"

namespace racing_game {

game::game(racing_engine::racing_engine&& engine)
    : logger_(engine::logging_system::get_logger(engine::logging_system::Logger::game)),
      engine_(std::move(engine)) {
  init_state();
  LOG_INFO(logger_, "game created");
}

std::expected<game, std::string> game::create(std::string_view title) {
  auto* logger = engine::logging_system::get_logger(engine::logging_system::Logger::game);

  LOG_TRACE_L1(logger, "game::create() called");

  auto engine_init = racing_engine::racing_engine::create({.title = std::string(title)});
  if (!engine_init) {
    LOG_ERROR(logger, "failed to create engine: {}", engine_init.error());
    return std::unexpected(engine_init.error());
  }

  LOG_DEBUG(logger, "engine initialized");

  return game(std::move(engine_init.value()));
}

void game::run() {
  while (engine_.running()) {
    engine_.begin_frame();
    read_input();
    update();
    render();
    engine_.end_frame();
  }
}

void game::read_input() {
  const auto& input = engine_.input().state();
  player_input_ = {.acceleration = input.key_pressed(input::key::W) ? 1.0f : 0.0f,
                   .brake = input.key_pressed(input::key::S) ? 1.0f : 0.0f,
                   .steering = (input.key_pressed(input::key::A) ? -1.0f : 0.0f) +
                               (input.key_pressed(input::key::D) ? 1.0f : 0.0f),
                   .drift_active = input.key_pressed(input::key::SPACE)};
}

void game::update() {
  engine_.update_vehicles({player_input_}, {vehicle_speed_params_[0]});
  engine_.physics().step(engine_.dt());
}

void game::init_state() { create_car(grid_position::FIRST); }

void game::render() { render_physics_objects(); }

void game::render_physics_objects() {
  const auto cars =
      engine_.registry().view<const physics::physic_object_key, const render::texture_info>();
  for (const auto& [entity, physics_key, texture_info] : cars.each()) {
    const auto position = engine_.physics().get_position(physics_key);
    const auto rectangle = engine_.physics().get_rectangle(physics_key);

    // LOG_TRACE_L3(logger_, "car position is {}, car sizes {}", position.x(), rectangle.h);
    engine_.renderer().render_rectangle(position, engine::meters_to_pixels(rectangle),
                                        texture_info);
  }
}

// todo: pass car number instead of texture
// todo: also add additional info about texture offset
bool game::create_car(grid_position grid_position) {
  auto car_config_init = engine_.assets().open_config_file<config::car_config>("car.toml");
  if (!car_config_init) {
    LOG_ERROR(logger_, "failed to load car config car.toml");
    return false;
  }

  const auto* car_config = std::move(car_config_init.value());
  const auto& [default_car_texture, default_texture_rotation, sprite_config, physics] = *car_config;

  const auto car_texture = engine_.assets().open_image(sprite_config.texture);
  if (!car_texture) {
    LOG_WARNING(logger_, "failed to load texture {}: {}", sprite_config.texture,
                car_texture.error());
    return false;
  }
  const auto texture_id = engine_.renderer().load_texture(car_texture.value());
  if (texture_id == render::INVALID_TEXTURE_ID) {
    LOG_WARNING(logger_, "texture manager internal error");
    return false;
  }

  auto id = engine_.registry().create();
  const auto core_id = engine_.physics().create_dynamic_physic_object(
      {200.0f, 200.0f, 90.0f}, physics.car_size, {physics.car_weight, 0.0f, 0.0f, 0.f},
      car_config->physics.vehicle_params.damping_params);
  vehicle_speed_params_.push_back(car_config->physics.vehicle_params.force_params);

  LOG_TRACE_L3(logger_, "default car is {}", sprite_config.default_car);
  engine::vec4 car_offset = car_config->get_car_offset(sprite_config.default_car,
                                                       car_texture->width, car_texture->height);

  LOG_TRACE_L1(logger_, "car offset is {}, {}, {}, {}", car_offset.x(), car_offset.y(),
               car_offset.z(), car_offset.w());

  engine_.registry().emplace<::physics::physic_object_key>(id, core_id);
  engine_.registry().emplace<render::texture_info>(id, texture_id, default_texture_rotation,
                                                   car_offset);

  return true;
}
}  // namespace racing_game