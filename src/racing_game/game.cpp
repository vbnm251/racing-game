#include "game.h"

#include <quill/Frontend.h>
#include <quill/LogMacros.h>

#include "../core/assets_manager.h"
#include "input/keycodes.h"

namespace racing_game {
game::game() : logger_(engine::logging_system::get_logger(engine::logging_system::Logger::game)) {}

game::game(engine::assets_manager&& assets_manager, render::render_system&& render_system,
           physics::physics_system&& physics_system, input::input_system&& input_system)
    : logger_(engine::logging_system::get_logger(engine::logging_system::Logger::game)),
      assets_manager_(std::move(assets_manager)),
      render_system_(std::move(render_system)),
      physics_system_(std::move(physics_system)),
      input_system_(std::move(input_system)) {}

std::expected<game, std::string> game::create(std::string_view title) {
  auto* logger = engine::logging_system::get_logger(engine::logging_system::Logger::game);

  LOG_TRACE_L1(logger, "game::create() called");

  auto render_system_init =
      render::render_system::create({.title = std::string(title), .width = 1920, .height = 1080});
  if (!render_system_init) {
    LOG_ERROR(logger, "failed to create render system {}", render_system_init.error());
    return std::unexpected(render_system_init.error());
  }

  auto assets_system_init = engine::assets_manager::create("assets/");

  auto physics_system_init = physics::physics_system::create();

  auto input_system_init = input::input_system::create();

  LOG_DEBUG(logger, "all game systems initialized");

  auto new_game = game(std::move(assets_system_init), std::move(render_system_init.value()),
                       std::move(physics_system_init), std::move(input_system_init));

  new_game.init_state();

  LOG_INFO(logger, "game created");

  return new_game;
}

bool game::running() const { return !input_system_.quit_requested(); }

void game::render() const {
  render_system_.clear();
  render_physics_objects();
  render_system_.present();
}

void game::read_input() {
  input_system_.handle_events();
  const auto& input = input_system_.state();
  player_input_ = {.acceleration = input.key_pressed(input::key::W) ? 1.0f : 0.0f,
                   .brake = input.key_pressed(input::key::S) ? 1.0f : 0.0f,
                   .steering = (input.key_pressed(input::key::A) ? -1.0f : 0.0f) +
                               (input.key_pressed(input::key::D) ? 1.0f : 0.0f),
                   .drift_active = input.key_pressed(input::key::SPACE)};
}

void game::init_state() { create_car(grid_position::FIRST); }

void game::render_physics_objects() const {
  const auto cars = registry_.view<const physics::physic_object_key, const render::texture_info>();
  for (const auto& [entity, physics_key, texture_info] : cars.each()) {
    const auto position = physics_system_.get_position(physics_key);
    const auto rectangle = physics_system_.get_rectangle(physics_key);

    // LOG_TRACE_L3(logger_, "car position is {}, car sizes {}", position.x(), rectangle.h);
    render_system_.render_rectangle(position, engine::meters_to_pixels(rectangle), texture_info);
  }
}

void game::update() { physics_system_.update_objects({player_input_}, DT); }

// todo: pass car number instead of texture
// todo: also add additional info about texture offset
bool game::create_car(grid_position grid_position) {
  auto car_config_init = assets_manager_.open_config_file<config::car_config>("car.toml");
  if (!car_config_init) {
    LOG_ERROR(logger_, "failed to load car config car.toml");
    return false;
  }

  const auto* car_config = std::move(car_config_init.value());
  const auto& [default_car_texture, default_texture_rotation, sprite_config, physics] = *car_config;

  const auto car_texture = assets_manager_.open_image(sprite_config.texture);
  if (!car_texture) {
    LOG_WARNING(logger_, "failed to load texture {}: {}", sprite_config.texture,
                car_texture.error());
    return false;
  }
  const auto texture_id = render_system_.load_texture(car_texture.value());
  if (texture_id == render::INVALID_TEXTURE_ID) {
    LOG_WARNING(logger_, "texture manager internal error");
    return false;
  }

  auto id = registry_.create();
  const auto core_id = physics_system_.create_vehicle(
      static_cast<std::size_t>(id), {200.0f, 200.0f, 90.0f}, physics.car_size,
      {physics.car_weight, 0.0f, 0.0f, 0.f}, car_config->physics.vehicle_params);

  LOG_TRACE_L3(logger_, "default car is {}", sprite_config.default_car);
  engine::vec4 car_offset = car_config->get_car_offset(sprite_config.default_car,
                                                       car_texture->width, car_texture->height);

  LOG_TRACE_L1(logger_, "car offset is {}, {}, {}, {}", car_offset.x(), car_offset.y(),
               car_offset.z(), car_offset.w());

  registry_.emplace<::physics::physic_object_key>(id, core_id);
  registry_.emplace<render::texture_info>(id, texture_id, default_texture_rotation, car_offset);

  return true;
}
}  // namespace racing_game