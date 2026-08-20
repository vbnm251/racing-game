#ifndef CAMERA_H
#define CAMERA_H

#include "basic_types.h"

namespace render {
class camera {
 public:
  camera() = default;
  camera(const camera&) = default;
  camera& operator=(const camera&) = default;
  camera(camera&&) = default;
  camera& operator=(camera&&) = default;
  ~camera() = default;

  void shift(engine::vec2 shift_vec);
  void rotate(float angle);

  engine::vec2 get_world_coordinates(engine::vec2 camera_po);
  engine::vec2 get_camera_coordinates(engine::vec2 world_pos);

  float world_width();
  float world_height();

  bool in_camera_field(engine::vec2 world_pos, engine::rectangle rect);
  bool on_screen(engine::vec2 camera_pos, engine::rectangle rect);

  float zoom();
  void set_zoom(float zoom);

  std::pair<engine::position, engine::rectangle> get_bounding_box();

 private:
  // todo
};
}  // namespace render

#endif