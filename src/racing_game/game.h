#ifndef GAME_H
#define GAME_H

#include <expected>

#include "logging_system.h"
#include "racing_engine/car_config.h"
#include "racing_engine/engine.h"

namespace racing_game {
struct game {
 private:
  engine::logger* logger_;
  racing_engine::racing_engine engine_;

  // TODO: maybe store player ecs index
  std::vector<physics::vehicle::vehicle_speed_params> vehicle_speed_params_;
  racing_engine::vehicle_control player_input_;

  std::expected<void, std::string> init_state();
  void render_physics_objects();
  bool create_car(grid_position grid_position = grid_position::FIRST);

  explicit game(racing_engine::racing_engine&& engine);

 public:
  static std::expected<game, std::string> create(std::string_view title);

  game(const game&) = delete;
  game& operator=(const game&) = delete;
  game(game&&) = default;
  game& operator=(game&&) = default;

  void run();

  // todo: toggle initialized and not initialized state and add logging on game close
  ~game() = default;

 private:
  // game logic methods (called inside run loop)
  void read_input();
  void update();
  void render();
};
}  // namespace racing_game
#endif  // GAME_H