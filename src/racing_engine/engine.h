#ifndef RACING_ENGINE_H
#define RACING_ENGINE_H
#include <entt/entity/registry.hpp>
#include <expected>

#include "input/input_system.h"
#include "logging_system.h"
#include "physics/physics_system.h"
#include "physics/vehicle.h"
#include "render/render_system.h"
#include "track.h"
#include "utils/assets_manager.h"
#include "utils/camera.h"

namespace racing_engine {

struct engine_config {
  std::string title;
  int width = 1920;
  int height = 1080;
  std::string assets_path = "assets/";
};

struct vehicle_control {
  float acceleration = 0.0f;  // from 0 to 1
  float brake = 0.0f;
  float steering = 0.0f;  // from -1 to 1
  bool drift_active = false;
};

class racing_engine {
 public:
  static std::expected<racing_engine, std::string> create(engine_config config);

  racing_engine(const racing_engine&) = delete;
  racing_engine& operator=(const racing_engine&) = delete;
  racing_engine(racing_engine&&) = default;
  racing_engine& operator=(racing_engine&&) = default;
  ~racing_engine() = default;

  // subsystem access
  const input::input_system& input() const;
  input::input_system& input();

  const render::render_system& renderer() const;
  render::render_system& renderer();
  engine::camera& camera() { return camera_; }

  const physics::physics_system& physics() const;
  physics::physics_system& physics();

  engine::assets_manager& assets();
  entt::registry& registry();

  const track& current_track() const;

  // frame management
  bool running() const;
  void begin_frame();
  void end_frame() const;

  // engine constants
  static float dt();

  // vehicle management
  void update_vehicles(const std::vector<vehicle_control>& controls,
                       const std::vector<physics::vehicle::vehicle_speed_params>& speed_params);

  // track management
  bool load_track(const std::string& map_file);

  // positions and sizes are in meters
  // sprite angles are in degrees
  void render_world_rectangle(engine::position pos, engine::rectangle size,
                              const render::texture_info& texture) const;
  void render_track() const;

 private:
  static constexpr float DT = 1.0f / 60.0f;

  engine::logger* logger_;
  entt::registry registry_;
  engine::assets_manager assets_manager_;
  render::render_system render_system_;
  physics::physics_system physics_system_;
  input::input_system input_system_;
  engine::camera camera_;

  track track_;

  racing_engine(engine::assets_manager&& assets_manager, render::render_system&& render_system,
                physics::physics_system&& physics_system, input::input_system&& input_system,
                engine::camera&& camera);

  // track loading helpers
  bool load_tileset(const std::string& tileset_path);
  void load_object_layers(const config::track_config& cfg);
};

}  // namespace racing_engine

#endif  // RACING_ENGINE_H
