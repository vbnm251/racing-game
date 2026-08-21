#ifndef GAME_H
#define GAME_H

#include "car_config.h"
#include "logging_system.h"
#include "racing_engine/engine.h"

namespace racing_game {
struct game {
 private:
  engine::logger* logger_;
  std::reference_wrapper<racing_engine::racing_engine> engine_;

  // TODO: maybe store player ecs index
  physics::vehicle::vehicle_control player_input_;

  void render_physics_objects() const;
  bool create_car(grid_position grid_position = grid_position::FIRST);
  void init_state();

 public:
  explicit game(racing_engine::racing_engine& engine);

  game(const game&) = delete;
  game& operator=(const game&) = delete;
  game(game&&) = default;
  game& operator=(game&&) = default;

  // game logic methods
  void read_input();
  void update();
  void render() const;

  // todo: toggle initialized and not initialized state and add logging on game close
  ~game() = default;
};
}  // namespace racing_game
#endif  // GAME_H