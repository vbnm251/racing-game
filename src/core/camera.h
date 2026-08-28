#ifndef CAMERA_H
#define CAMERA_H

#include "basic_types.h"

namespace engine {
class camera {
 public:
  camera() = default;
  camera(float screen_width, float screen_height);
  camera(const camera&) = default;
  camera& operator=(const camera&) = default;
  camera(camera&&) = default;
  camera& operator=(camera&&) = default;
  ~camera() = default;

  void shift(vec2 shift_vec);
  void rotate(float angle);

  vec2 get_world_coordinates(vec2 camera_pos) const;
  vec2 get_camera_coordinates(vec2 world_pos) const;

  float world_width() const;
  float world_height() const;

  bool in_camera_field(vec2 world_pos, rectangle rect) const;
  bool on_screen(vec2 camera_pos, rectangle rect) const;

  float zoom() const;
  void set_zoom(float zoom);

  std::pair<position, rectangle> get_bounding_box() const;
  vec4 get_parallel_bounding_box() const;

 private:
  vec2 position_ = vec2::Zero();
  float rotation_ = 0.0f;
  float zoom_ = 1.0f;
  float screen_width_ = 1920.0f;
  float screen_height_ = 1080.0f;
};
}  // namespace engine

#endif