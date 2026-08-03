#include "game.h"

#include <quill/Frontend.h>
#include <quill/LogMacros.h>

#include "assets_manager.h"
#include "input/keycodes.h"

namespace engine {
game::game() : logger_(logging_system::get_game_logger()) {}

game::game(assets::assets_manager&& assets_manager, render::render_system&& render_system,
           core::physics_system&& physics_system, input::input_system&& input_system)
    : logger_(logging_system::get_game_logger()),
      assets_manager_(std::move(assets_manager)),
      render_system_(std::move(render_system)),
      physics_system_(std::move(physics_system)),
      input_system_(std::move(input_system)) {}

std::expected<game, std::string> game::create(std::string_view title) {
  auto* logger = logging_system::get_game_logger();

  LOG_TRACE_L1(logger, "game::create() called");

  auto render_system_init =
      render::render_system::create({.title = std::string(title), .width = 1920, .height = 1080});
  if (!render_system_init) {
    LOG_ERROR(logger, "failed to create render system {}", render_system_init.error());
    return std::unexpected(render_system_init.error());
  }

  auto assets_system_init = assets::assets_manager::load("assets/", {"car.toml"});
  if (!assets_system_init) {
    LOG_ERROR(logger, "failed to initialized assets system: {}", assets_system_init.error());
  }

  auto physics_system_init = core::physics_system::create();

  auto input_system_init = input::input_system::create();

  LOG_DEBUG(logger, "all game systems initialized");

  auto new_game = game(std::move(assets_system_init.value()), std::move(render_system_init.value()),
                       std::move(physics_system_init), std::move(input_system_init));

  new_game.init_state();

  LOG_INFO(logger, "game created");

  return new_game;
}

bool game::running() const { return !input_system_.quit_requested(); }

void game::render() const {
  render_system_.clear();
  render_cars();
  render_system_.present();
}

void game::read_input() {
  input_system_.handle_events();
  const auto& input = input_system_.state();
  player_input = {.acceleration = input.key_pressed(input::key::W) ? 1.0f : 0.0f,
                  .brake = input.key_pressed(input::key::S) ? 1.0f : 0.0f,
                  .steering = (input.key_pressed(input::key::A) ? -1.0f : 0.0f) +
                              (input.key_pressed(input::key::D) ? 1.0f : 0.0f),
                  .drift_active = input.key_pressed(input::key::SPACE)};
}

void game::init_state() { create_car("assets/fer.png1", grid_position::FIRST); }

void game::render_cars() const {
  // todo: maybe get all cars simultaneously
  const auto cars = registry_.view<const core::PhysicObjectKey, const render::texture_info>();
  for (const auto& [entity, physics_key, texture_info] : cars.each()) {
    const auto position = physics_system_.get_position(physics_key);
    const auto rectangle = physics_system_.get_rectangle(physics_key);

    // LOG_TRACE_L3(logger_, "car position is {}, car sizes {}", position.x(), rectangle.h);
    render_system_.render_rectangle(position, rectangle, texture_info);
  }
}

void game::update() {
  physics_system_.update_physics(DT);
  physics_system_.update_objects({player_input}, DT);
}

// todo: pass car number
// todo: also add additional info about texture offset
bool game::create_car(const std::string& texture_path, grid_position grid_position) {
  const auto& [default_car_texture, default_texture_rotation, sprite_config, physics] =
      assets_manager_.get_car_config();

  auto car_texture = assets_manager_.open_image(sprite_config.texture);
  bool used_default = false;
  if (!car_texture) {
    LOG_WARNING(logger_, "texture path {} is invalid, using default {}", sprite_config.texture,
                default_car_texture);
    car_texture = assets_manager_.open_image(default_car_texture);
    if (!car_texture) {
      LOG_CRITICAL(logger_, "default texture {} not found", default_car_texture);
      return false;
    }
    used_default = true;
  }
  auto texture_id = render_system_.load_texture(
      {car_texture->width, car_texture->height, car_texture->pixels.get()});
  if (texture_id == render::INVALID_TEXTURE_ID) {
    LOG_ERROR(logger_, "texture manager inner error: {}");
    return false;
  }

  // todo: implement position logic depending on track and grid_position
  auto id = registry_.create();
  const auto core_id = physics_system_.create_dynamic_object(
      static_cast<std::size_t>(id), {200.0f, 200.0f, physics.default_car_rotation},
      physics.car_size, {physics.car_weight, 0.0f, 0.0f, 0.f});

  LOG_TRACE_L3(logger_, "default car is {}", sprite_config.default_car);

  vec4 car_offset = used_default
                        ? vec4(0.0f, 0.0f, 0.0f, 0.0f)
                        : assets_manager_.get_car_offset(sprite_config.default_car,
                                                         car_texture->width, car_texture->height);

  registry_.emplace<core::PhysicObjectKey>(id, core_id);
  registry_.emplace<render::texture_info>(id, texture_id, default_texture_rotation, car_offset);

  return true;
}
}  // namespace engine