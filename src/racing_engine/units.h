#ifndef RACING_UNITS_H
#define RACING_UNITS_H

#include <numbers>

namespace engine {

inline constexpr float PIXELS_PER_METER = 40.0f;

constexpr float pixels_to_meters(float pixels) { return pixels / PIXELS_PER_METER; }

constexpr float pixels_to_meters(int pixels) {
  return pixels_to_meters(static_cast<float>(pixels));
}

constexpr float degrees_to_radians(float degrees) {
  return degrees * (std::numbers::pi_v<float> / 180.0f);
}

constexpr float radians_to_degrees(float radians) {
  return radians * (180.0f / std::numbers::pi_v<float>);
}

}  // namespace engine

#endif  // RACING_UNITS_H
