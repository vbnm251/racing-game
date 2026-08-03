#ifndef GAME_H
#define GAME_H

#include "assets_manager.h"
#include "core/physics_system.h"
#include "entt/entt.hpp"
#include "input/input_system.h"
#include "logging_system.h"
#include "render/render_system.h"

namespace engine {
struct game {
 private:
  static constexpr float DT = 1.0 / 60.0f;

  logger* logger_;
  entt::registry registry_;
  assets::assets_manager assets_manager_;
  render::render_system render_system_;
  core::physics_system physics_system_;
  input::input_system input_system_;

  core::physic_object_control player_input;

  game();

  game(assets::assets_manager&& assets_manager, render::render_system&& render_system,
       core::physics_system&& physics_system, input::input_system&& input_system);

  // CAR METHODS

  // todo: add more information like positions etc
  bool create_car(const std::string& texture_path = "assets/gt3-cars.png",
                  grid_position grid_position = grid_position::FIRST);

  void init_state();

  void render_cars() const;

  // EntityKey create_player(GridPosition grid_position);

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
}  // namespace engine
#endif  // GAME_H