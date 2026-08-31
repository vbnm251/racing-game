#include "engine.h"

#include <quill/Frontend.h>
#include <quill/LogMacros.h>

#include "car_config.h"

namespace racing_engine {

racing_engine::racing_engine(engine::assets_manager&& assets_manager,
                             render::render_system&& render_system,
                             physics::physics_system&& physics_system,
                             input::input_system&& input_system)
    : logger_(engine::logging_system::get_logger(engine::logging_system::Logger::game)),
      assets_manager_(std::move(assets_manager)),
      render_system_(std::move(render_system)),
      physics_system_(std::move(physics_system)),
      input_system_(std::move(input_system)) {}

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

  LOG_DEBUG(logger, "all engine systems initialized");

  return racing_engine(std::move(assets_system_init), std::move(render_system_init.value()),
                       std::move(physics_system_init), std::move(input_system_init));
}

const input::input_system& racing_engine::input() const { return input_system_; }
input::input_system& racing_engine::input() { return input_system_; }

const render::render_system& racing_engine::renderer() const { return render_system_; }
render::render_system& racing_engine::renderer() { return render_system_; }

const physics::physics_system& racing_engine::physics() const { return physics_system_; }
physics::physics_system& racing_engine::physics() { return physics_system_; }

engine::assets_manager& racing_engine::assets() { return assets_manager_; }

entt::registry& racing_engine::registry() { return registry_; }

bool racing_engine::running() const { return !input_system_.quit_requested(); }

void racing_engine::begin_frame() {
  input_system_.handle_events();
  render_system_.clear();
}

void racing_engine::end_frame() const { render_system_.present(); }

float racing_engine::dt() { return DT; }

}  // namespace racing_engine