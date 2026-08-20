#include <quill/LogMacros.h>

#include "logging_system.h"
#include "racing_game/game.h"

int main(int argc, char* argv[]) {
  // todo: add config
  auto* logger = engine::logging_system::init();

  LOG_INFO(logger, "app launched...");

  auto game_init = racing_game::game::create("racing2d");
  if (!game_init) {
    LOG_CRITICAL(logger, "Failed to initialize game {}", game_init.error());
    return EXIT_FAILURE;
  }
  LOG_INFO(logger, "game initialized");

  auto game = std::move(game_init.value());
  while (game.running()) {
    game.read_input();
    game.update();
    game.render();
  }

  return 0;
}