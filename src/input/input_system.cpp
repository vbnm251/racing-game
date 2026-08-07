#include "input_system.h"

#include <SDL3/SDL.h>

namespace input {
bool input_state::key_pressed(std::uint8_t scancode) const { return keys[scancode]; }

input_system input_system::create() {
  input_system sys;
  sys.quit_requested_ = false;
  sys.logger_ = engine::logging_system::get_logger(engine::logging_system::Logger::input);
  return sys;
}

void input_system::handle_events() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    switch (e.type) {
      case SDL_EVENT_QUIT:
        LOG_TRACE_L1(logger_, "quit requested");
        quit_requested_ = true;
        break;
      case SDL_EVENT_KEY_DOWN:
        if (e.key.scancode < input_state::KEY_COUNT) {
          state_.keys[e.key.scancode] = true;
        }
        break;
      case SDL_EVENT_KEY_UP:
        if (e.key.scancode < input_state::KEY_COUNT) {
          state_.keys[e.key.scancode] = false;
        }
        break;
      default:
        break;
    }
  }
}

bool input_system::quit_requested() const { return quit_requested_; }

const input_state& input_system::state() const { return state_; }
}  // namespace input