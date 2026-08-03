#ifndef RACING_RENDER_TYPES_H
#define RACING_RENDER_TYPES_H

#include "texture_system.h"

namespace render {
struct texture_info {
  texture_id source;
  float texture_rotation;
  engine::vec4 offset;
};
}  // namespace render

#endif  // RACING_RENDER_TYPES_H