#include "sdl_handles.h"

#include <cassert>

namespace render {
graphic_context::graphic_context(graphic_context&& other) noexcept
    : initialized_(other.initialized_) {
  other.initialized_ = false;
}

graphic_context& graphic_context::operator=(graphic_context&& other) noexcept {
  if (&other != this) {
    graphic_context tmp{std::move(other)};
    std::swap(initialized_, tmp.initialized_);
  }
  return *this;
}

std::expected<graphic_context, std::string> graphic_context::init() {
  if (ref_count == 0) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
      return std::unexpected(SDL_GetError());
    }
    // TODO: set metadata or smth like that
  }
  ++ref_count;
  graphic_context ctx;
  ctx.initialized_ = true;
  return ctx;
}

graphic_context::~graphic_context() {
  if (initialized_) {
    if (ref_count == 1) {
      SDL_Quit();
    }
    --ref_count;
  }
}

void window::window_deleter::operator()(SDL_Window* window) const { SDL_DestroyWindow(window); }

window::window(SDL_Window* window) : window_(window) {}

SDL_Window* window::get() const { return window_.get(); }

std::expected<window, std::string> window::create(const std::string& title, int width, int height) {
  auto* sdl_window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_RESIZABLE);
  if (sdl_window == nullptr) {
    return std::unexpected(SDL_GetError());
  }
  return window{sdl_window};
}

void renderer::renderer_deleter::operator()(SDL_Renderer* renderer) const {
  SDL_DestroyRenderer(renderer);
}

renderer::renderer(SDL_Renderer* renderer) : renderer_(renderer) {}

SDL_Renderer* renderer::get() const { return renderer_.get(); }

std::expected<renderer, std::string> renderer::create(const window& window) {
  auto* sdl_renderer = SDL_CreateRenderer(window.get(), nullptr);
  if (sdl_renderer == nullptr) {
    return std::unexpected(SDL_GetError());
  }
  return renderer{sdl_renderer};
}
}  // namespace render