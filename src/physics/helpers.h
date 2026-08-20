#ifndef RACING_HELPERS_H
#define RACING_HELPERS_H
#include <numbers>

#include "basic_types.h"

namespace math {
inline void shift(engine::position& pos, engine::vec2 shift_vec) {
  pos.x() += shift_vec.x();
  pos.y() += shift_vec.y();
}

inline void rotate(engine::position& pos, float rotation) { pos.z() += rotation; }

inline float deg_to_rad(float deg) { return deg * (static_cast<float>(std::numbers::pi) / 180.0f); }

inline float square(engine::rectangle rect) { return rect.w * rect.h; }

inline float moment_of_inertia(engine::rectangle rect, float weight) {
  return (weight / 12.0f) * (rect.w * rect.w + rect.h * rect.h);
}

inline float subtract(float current_velocity, float delta) {
  float new_magnitude = std::max(0.0f, std::abs(current_velocity) - delta);
  return std::copysign(new_magnitude, current_velocity);
}
}  // namespace math

#endif  // RACING_HELPERS_H