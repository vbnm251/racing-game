#ifndef SDL_HANDLE_H
#define SDL_HANDLE_H

#include <SDL3/SDL.h>

#include <expected>
#include <memory>
#include <string>

namespace render {
struct graphic_context {
 private:
  static inline std::size_t ref_count = 0;
  bool initialized_ = false;

 public:
  graphic_context() = default;

  graphic_context(const graphic_context&) = delete;

  graphic_context& operator=(const graphic_context&) = delete;

  graphic_context(graphic_context&& other) noexcept;

  graphic_context& operator=(graphic_context&& other) noexcept;

  static std::expected<graphic_context, std::string> init();

  ~graphic_context();
};

struct window {
  friend struct render_system;

 private:
  struct window_deleter {
    void operator()(SDL_Window* window) const;
  };

  std::unique_ptr<SDL_Window, window_deleter> window_;

  window() = default;

  explicit window(SDL_Window* window);

 public:
  window(const window&) = delete;

  window& operator=(const window&) = delete;

  window(window&&) = default;

  window& operator=(window&&) = default;

  ~window() = default;

  SDL_Window* get() const;

  static std::expected<window, std::string> create(const std::string& title, int width, int height);
};

struct renderer {
  friend struct render_system;

 private:
  struct renderer_deleter {
    void operator()(SDL_Renderer* renderer) const;
  };

  std::unique_ptr<SDL_Renderer, renderer_deleter> renderer_;

  renderer() = default;

  explicit renderer(SDL_Renderer* renderer);

 public:
  renderer(const renderer&) = delete;

  renderer& operator=(const renderer&) = delete;

  renderer(renderer&&) = default;

  renderer& operator=(renderer&&) = default;

  ~renderer() = default;

  SDL_Renderer* get() const;

  static std::expected<renderer, std::string> create(const window& window);
};
}  // namespace render

#endif