#ifndef RACING_INPUT_SYSTEM_H
#define RACING_INPUT_SYSTEM_H

#include <cstdint>

#include "logging_system.h"

namespace input {
struct input_state {
  static constexpr std::size_t KEY_COUNT = 256;

  bool keys[KEY_COUNT] = {};

  bool key_pressed(std::uint8_t scancode) const;
};

class input_system {
 public:
  static input_system create();

  input_system() = default;

  input_system(input_system const&) = delete;

  input_system& operator=(input_system const&) = delete;

  input_system(input_system&&) = default;

  input_system& operator=(input_system&&) = default;

  ~input_system() = default;

  void handle_events();

  bool quit_requested() const;

  const input_state& state() const;

 private:
  engine::logger* logger_;
  bool quit_requested_ = false;
  input_state state_;
};
}  // namespace input

#endif  // RACING_INPUT_SYSTEM_H