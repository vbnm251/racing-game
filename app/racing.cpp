#include <quill/LogMacros.h>

#include "logging_system.h"
#include "racing_engine/engine.h"
#include "racing_game/game.h"

int main(int argc, char* argv[]) {
  // todo: add config
  auto* logger = engine::logging_system::init();

  LOG_INFO(logger, "app launched...");

  auto engine_init = racing_engine::racing_engine::create({.title = "racing2d"});
  if (!engine_init) {
    LOG_CRITICAL(logger, "Failed to initialize engine {}", engine_init.error());
    return EXIT_FAILURE;
  }
  LOG_INFO(logger, "engine initialized");

  auto engine = std::move(engine_init.value());
  auto game = racing_game::game(engine);

  while (engine.running()) {
    engine.begin_frame();
    game.read_input();
    game.update();
    game.render();
    engine.end_frame();
  }

  return 0;
}