#ifndef RACING_UNITS_H
#define RACING_UNITS_H

namespace engine {

inline constexpr float PIXELS_PER_METER = 40.0f;

constexpr float pixels_to_meters(float pixels) { return pixels / PIXELS_PER_METER; }

constexpr float pixels_to_meters(int pixels) {
  return pixels_to_meters(static_cast<float>(pixels));
}

}  // namespace engine

#endif  // RACING_UNITS_H
