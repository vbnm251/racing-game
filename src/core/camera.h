#ifndef CAMERA_H
#define CAMERA_H

#include "basic_types.h"

namespace engine {
class camera {
 public:
  camera() = default;
  camera(const camera&) = default;
  camera& operator=(const camera&) = default;
  camera(camera&&) = default;
  camera& operator=(camera&&) = default;
  ~camera() = default;

  void shift(vec2 shift_vec);
  void rotate(float angle);

  vec2 get_world_coordinates(vec2 camera_po);
  vec2 get_camera_coordinates(vec2 world_pos);

  float world_width();
  float world_height();

  bool in_camera_field(vec2 world_pos, rectangle rect);
  bool on_screen(vec2 camera_pos, rectangle rect);

  float zoom();
  void set_zoom(float zoom);

  std::pair<position, rectangle> get_bounding_box();

 private:
  // todo
};
}  // namespace render

#endif