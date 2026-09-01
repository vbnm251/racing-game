#include "texture_system.h"

#include <SDL3/SDL.h>

#include <memory>

#include "logging_system.h"

namespace render {
texture_ptr make_texture_ptr(render::texture* texture) {
  return std::shared_ptr<render::texture>(texture, texture_deleter{});
}

void texture_deleter::operator()(SDL_Texture* texture) const {
  if (texture) {
    SDL_DestroyTexture(texture);
  }
}

void sdl_surface_deleter::operator()(SDL_Surface* s) const {
  if (s) {
    SDL_DestroySurface(s);
  }
}

// returns render::INVALID_TEXTURE_ID on failure
texture_id texture_system::load_texture(const renderer& renderer, const engine::raw_image& img) {
  auto* logger = engine::logging_system::get_logger(engine::logging_system::Logger::render);

  const int pitch = img.width * 4;
  // Use a unique_ptr for automatic memory management of the surface
  const std::unique_ptr<SDL_Surface, sdl_surface_deleter> surface(
      SDL_CreateSurfaceFrom(img.width, img.height, SDL_PIXELFORMAT_RGBA32, img.pixels, pitch));

  if (!surface) {
    LOG_WARNING(logger, "Failed to create surface: {}", SDL_GetError());
    return INVALID_TEXTURE_ID;
  }

  SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer.get(), surface.get());

  if (texture == nullptr) {
    LOG_WARNING(logger, "Failed to create texture from surface: {}", SDL_GetError());
    return INVALID_TEXTURE_ID;
  }
  const texture_id new_texture_id = textures_.size();
  textures_.push_back(make_texture_ptr(texture));
  return new_texture_id;
}

texture_ptr texture_system::get_texture(texture_id id) const {
  assert(id != INVALID_TEXTURE_ID && "invalid id");
  assert(id < textures_.size() && "id >= textures.size()");
  // if (id >= textures.size()) {
  //   return nullptr;
  // }
  return textures_[id];
}
}  // namespace render