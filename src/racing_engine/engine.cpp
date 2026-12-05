#include "engine.h"

#include <quill/Frontend.h>
#include <quill/LogMacros.h>

#include "car_config.h"
#include "track_config.h"

namespace racing_engine {

racing_engine::racing_engine(engine::assets_manager&& assets_manager,
                             render::render_system&& render_system,
                             physics::physics_system&& physics_system,
                             input::input_system&& input_system, engine::camera&& camera)
    : logger_(engine::logging_system::get_logger(engine::logging_system::Logger::game)),
      assets_manager_(std::move(assets_manager)),
      render_system_(std::move(render_system)),
      physics_system_(std::move(physics_system)),
      input_system_(std::move(input_system)),
      camera_(std::move(camera)) {}

// --- engine creation ---

std::expected<racing_engine, std::string> racing_engine::create(engine_config config) {
  auto* logger = engine::logging_system::get_logger(engine::logging_system::Logger::game);

  LOG_TRACE_L1(logger, "racing_engine::create() called");

  auto render_system_init = render::render_system::create(
      {.title = std::move(config.title), .width = config.width, .height = config.height});
  if (!render_system_init) {
    LOG_ERROR(logger, "failed to create render system {}", render_system_init.error());
    return std::unexpected(render_system_init.error());
  }

  auto assets_system_init = engine::assets_manager::create(std::move(config.assets_path));

  auto physics_system_init = physics::physics_system::create();

  auto input_system_init = input::input_system::create();

  auto camera = engine::camera::create(config.width, config.height);

  LOG_DEBUG(logger, "all engine systems initialized");

  return racing_engine(std::move(assets_system_init), std::move(render_system_init.value()),
                       std::move(physics_system_init), std::move(input_system_init), std::move(camera));
}

// --- vehicle management ---

void racing_engine::update_vehicles(
    const std::vector<vehicle_control>& controls,
    const std::vector<physics::vehicle::vehicle_speed_params>& speed_params) {
  auto obj = physics_system_.get_objects();
  const auto sizes = physics_system_.get_rectangles();

  for (std::size_t i = 0; i < controls.size(); ++i) {
    physics::vehicle::accelerate(
        obj[i], speed_params[i].acceleration_force * controls[i].acceleration, dt());
    physics::vehicle::brake(obj[i], speed_params[i].brake_force * controls[i].brake, dt());
    physics::vehicle::turn(
        obj[i], sizes[i], speed_params[i].max_wheel_angle * controls[i].steering,
        {
            speed_params[i].grip,
            speed_params[i].grip *
                (controls[i].drift_active ? speed_params[i].drift_grip_factor : 1.0f),
        },
        speed_params[i].cornering_stiffness, dt());
  }
}

// --- track loading ---

bool racing_engine::load_track(const std::string& map_file) {
  auto track_config_init = assets_manager_.open_config_file<config::track_config>(map_file);
  if (!track_config_init) {
    LOG_WARNING(logger_, "failed to load track config '{}'", map_file);
    return false;
  }
  const auto& cfg = *track_config_init.value();

  // resetting track
  track_ = track(cfg.tile_width, cfg.tile_height, cfg.map_width, cfg.map_height);

  LOG_DEBUG(logger_, "track dimensions: {}x{} tiles, tile size {}x{} px", cfg.map_width,
            cfg.map_height, cfg.tile_width, cfg.tile_height);

  if (!load_tileset(cfg.tileset_source)) {
    return false;
  }

  load_tile_layers(cfg);
  load_object_layers(cfg);

  LOG_INFO(logger_, "track '{}' loaded successfully", map_file);
  return true;
}

bool racing_engine::load_tileset(const std::string& tileset_path) {
  auto tileset_init = assets_manager_.open_config_file<config::tileset_config>(tileset_path);
  if (!tileset_init) {
    LOG_WARNING(logger_, "failed to load tileset '{}'", tileset_path);
    return false;
  }

  const auto& tileset = *tileset_init.value();
  for (const auto& tile_def : tileset.tiles) {
    auto image = assets_manager_.open_image(tile_def.image_path);
    if (!image) {
      LOG_WARNING(logger_, "failed to load tile image '{}', adding placeholder",
                  tile_def.image_path);
      track_.add_tile(tile_def.surface, render::INVALID_TEXTURE_ID);
      continue;
    }

    // might be invalid but that should be okay
    const auto texture_id = render_system_.load_texture(image.value());
    track_.add_tile(tile_def.surface, texture_id);
  }

  LOG_DEBUG(logger_, "tileset '{}' loaded: {} tiles", tileset.name, tileset.tiles.size());
  return true;
}

// todo: и все
void racing_engine::load_tile_layers(const config::track_config& cfg) {
  for (const auto& layer_def : cfg.tile_layers) {
    std::vector<tile> tiles;
    for (const auto& gid : layer_def.data) {
      if (!gid) {
        tiles.push_back({.id = 0, .flip_mask = 0});
        continue;
      }

      const auto flags = config::extract_flags(gid);
      const auto raw_id = config::strip_flags(gid);

      tiles.push_back({.id = raw_id, .flip_mask = flags});
    }

    track_.add_layer(tiles);

    LOG_DEBUG(logger_, "tile layer {} added", layer_def.name);
  }
}

// todo:
void racing_engine::load_object_layers(const config::track_config& cfg) {}

// todo:
void racing_engine::render_track() const {}

const input::input_system& racing_engine::input() const { return input_system_; }
input::input_system& racing_engine::input() { return input_system_; }

const render::render_system& racing_engine::renderer() const { return render_system_; }
render::render_system& racing_engine::renderer() { return render_system_; }

const physics::physics_system& racing_engine::physics() const { return physics_system_; }
physics::physics_system& racing_engine::physics() { return physics_system_; }

engine::assets_manager& racing_engine::assets() { return assets_manager_; }

entt::registry& racing_engine::registry() { return registry_; }

const track& racing_engine::current_track() const { return track_; }

bool racing_engine::running() const { return !input_system_.quit_requested(); }

void racing_engine::begin_frame() {
  input_system_.handle_events();
  render_system_.clear();
}

void racing_engine::end_frame() const { render_system_.present(); }

float racing_engine::dt() { return DT; }

}  // namespace racing_engine