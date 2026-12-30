#ifndef RACING_RENDER_TYPES_H
#define RACING_RENDER_TYPES_H

#include <cstdint>
#include <limits>

#include "basic_types.h"

namespace render {
using texture_id = std::uint16_t;
inline constexpr auto INVALID_TEXTURE_ID = std::numeric_limits<texture_id>::max();

struct texture_info {
  texture_id source = INVALID_TEXTURE_ID;
  float texture_rotation = 0.0f;  // radians
  engine::vec4 offset = engine::vec4::Zero();
};
}  // namespace render

#endif  // RACING_RENDER_TYPES_H
