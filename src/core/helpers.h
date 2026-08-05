#ifndef RACING_HELPERS_H
#define RACING_HELPERS_H
#include <numbers>

#include "basic_types.h"

namespace core {
inline void shift(engine::position& pos, engine::vec2 shift_vec) {
  pos.x() += shift_vec.x();
  pos.y() += shift_vec.y();
}

inline void rotate(engine::position& pos, float rotation) { pos.z() += rotation; }

inline float deg_to_rad(float deg) { return deg * (static_cast<float>(std::numbers::pi) / 180.0f); }

inline float square(engine::rectangle rect) { return rect.w * rect.h; }

// todo: something more friendly for avx
inline float apply_friction(float current_velocity, float friction_amount) {
  if (std::abs(current_velocity) <= friction_amount) {
    return 0.0f;
  }
  return std::copysign(std::abs(current_velocity) - friction_amount, current_velocity);
}
}  // namespace core

#endif  // RACING_HELPERS_H