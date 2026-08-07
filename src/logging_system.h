#ifndef RACING_LOGGING_SYSTEM_H
#define RACING_LOGGING_SYSTEM_H

#include <quill/Backend.h>
#include <quill/Frontend.h>
#include <quill/LogMacros.h>
#include <quill/sinks/ConsoleSink.h>

#include <array>
#include <cassert>
#include <type_traits>

namespace engine {
using logger = quill::Logger;

class logging_system {
 private:
  static inline logger* main_logger = nullptr;
  static constexpr auto CONSOLE_SINK = "console_sink";
  static constexpr auto MAIN_LOGGER = "main";

 public:
  enum class Logger : uint8_t { game, render, assets, input };

 private:
  static constexpr std::array logger_names = {"game", "render", "assets", "input"};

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
  static engine::logger* init() {
    if (initialized) {
      return main_logger;
    }

    quill::Backend::start();

    const auto console_sink = quill::Frontend::create_sink<quill::ConsoleSink>(CONSOLE_SINK);
    main_logger = quill::Frontend::create_logger(MAIN_LOGGER, console_sink);

    for (const auto name : logger_names) {
      quill::Frontend::create_logger(name, console_sink);
    }

    initialized = true;

    set_runtime_loglevel(quill::LogLevel::TraceL3);

    return main_logger;
  }

  static engine::logger* get_logger(Logger logger) {
    assert(initialized);
    return quill::Frontend::get_logger(logger_names[std::to_underlying(logger)]);
  }
};
}  // namespace engine
#endif  // RACING_LOGGING_SYSTEM_H