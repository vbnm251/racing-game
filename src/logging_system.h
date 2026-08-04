#ifndef RACING_LOGGING_SYSTEM_H
#define RACING_LOGGING_SYSTEM_H

#include <quill/Backend.h>
#include <quill/Frontend.h>
#include <quill/LogMacros.h>
#include <quill/sinks/ConsoleSink.h>

#include <cassert>

namespace engine {
using logger = quill::Logger;

class logging_system {
 private:
  static inline logger* main_logger_ = nullptr;
  static constexpr auto CONSOLE_SINK = "console_sink";
  static constexpr auto MAIN_LOGGER = "main";

  static constexpr auto RENDER_LOGGER = "render";
  static constexpr auto GAME_LOGGER = "game";
  static constexpr auto ASSETS_LOGGER = "assets";
  static constexpr auto INPUT_LOGGER = "input";

  static inline bool initialized = false;

  static void set_runtime_loglevel(quill::LogLevel level) {
    auto loggers = quill::Frontend::get_all_loggers();
    for (const auto& logger : loggers) {
      logger->set_log_level(level);
      LOG_DYNAMIC(logger, level, "logger_ {} got new runtime log level {}",
                  logger->get_logger_name(),
                  std::to_string(static_cast<std::underlying_type_t<quill::LogLevel>>(level)));
    }
  }

 public:
  static logger* init() {
    if (initialized) {
      return main_logger_;
    }

    quill::Backend::start();

    const auto console_sink = quill::Frontend::create_sink<quill::ConsoleSink>(CONSOLE_SINK);
    main_logger_ = quill::Frontend::create_logger(MAIN_LOGGER, console_sink);

    quill::Frontend::create_logger(GAME_LOGGER, console_sink);
    quill::Frontend::create_logger(RENDER_LOGGER, console_sink);
    quill::Frontend::create_logger(ASSETS_LOGGER, console_sink);
    quill::Frontend::create_logger(INPUT_LOGGER, console_sink);

    initialized = true;

    set_runtime_loglevel(quill::LogLevel::TraceL3);

    return main_logger_;
  }

  // todo: rewrite [[today]]
  static logger* get_game_logger() {
    assert(initialized);
    return quill::Frontend::get_logger(GAME_LOGGER);
  }

  static logger* get_render_logger() {
    assert(initialized);
    return quill::Frontend::get_logger(RENDER_LOGGER);
  }

  static logger* get_assets_logger() {
    assert(initialized);
    return quill::Frontend::get_logger(ASSETS_LOGGER);
  }

  static logger* get_input_logger() {
    assert(initialized);
    return quill::Frontend::get_logger(INPUT_LOGGER);
  }
};
}  // namespace engine
#endif  // RACING_LOGGING_SYSTEM_H