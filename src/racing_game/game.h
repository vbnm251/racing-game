#ifndef GAME_H
#define GAME_H

#include "../core/assets_manager.h"
#include "car_config.h"
#include "entt/entt.hpp"
#include "input/input_system.h"
#include "logging_system.h"
#include "physics//physics_system.h"
#include "render/render_system.h"

namespace racing_game {
struct game {
 private:
  static constexpr float DT = 1.0 / 60.0f;

  engine::logger* logger_;
  entt::registry registry_;
  engine::assets_manager assets_manager_;
  render::render_system render_system_;
  physics::physics_system physics_system_;
  input::input_system input_system_;

  // TODO: maybe store player ecs index
  physics::vehicle::vehicle_control player_input_;

  game();

  game(engine::assets_manager&& assets_manager, render::render_system&& render_system,
       physics::physics_system&& physics_system, input::input_system&& input_system);

  void render_physics_objects() const;
  bool create_car(grid_position grid_position = grid_position::FIRST);
  void init_state();

 public:
  static std::expected<game, std::string> create(std::string_view title);
  game(const game&) = delete;
  game& operator=(const game&) = delete;
  game(game&&) = default;
  game& operator=(game&&) = default;

  // REAL GAME METHODS
  bool running() const;
  void render() const;
  void read_input();
  void update();

  // todo: toggle initialized and not initialized state and add logging on game close
  ~game() = default;
};
}  // namespace racing_game
#endif  // GAME_H