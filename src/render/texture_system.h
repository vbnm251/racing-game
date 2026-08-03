#ifndef RACING_TEXTURE_MANAGER_H
#define RACING_TEXTURE_MANAGER_H

#include <limits>
#include <vector>

#include "basic_types.h"
#include "sdl_handles.h"

namespace render {
using texture = SDL_Texture;
using texture_ptr = std::shared_ptr<SDL_Texture>;
using texture_id = std::uint16_t;

constexpr auto INVALID_TEXTURE_ID = std::numeric_limits<texture_id>::max();

struct texture_deleter {
  void operator()(SDL_Texture* texture) const;
};

texture_ptr make_texture_ptr(SDL_Texture* texture);

struct sdl_surface_deleter {
  void operator()(SDL_Surface* s) const;
};

class texture_system {
 private:
  std::vector<texture_ptr> textures_;

 public:
  texture_id load_texture(const renderer& renderer, const engine::raw_image& img);

  texture_ptr get_texture(texture_id id) const;
};
}  // namespace render

#endif  // RACING_TEXTURE_MANAGER_H