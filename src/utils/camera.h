#ifndef CAMERA_H
#define CAMERA_H

#include <Eigen/Geometry>

#include "basic_types.h"

namespace engine {
class camera {
 public:
  camera(float screen_width, float screen_height);
  static camera create(float screen_width, float screen_height);

  // the initial view covers [0, width) x [0, height)
  void set_center(vec2 world_pos);
  void shift(vec2 delta);
  vec2 center() const;

  // translation from the initial center
  vec2 translation() const;

  // positive rad spins clockwise
  void rotate(float rad);
  float rotation() const;
  float rotation_degrees() const;

  // scale along world axes before rotating
  // invalid zoom requests leave both axes unchanged
  void zoom(float factor);
  void zoom(float x_factor, float y_factor);
  vec2 scale() const;

  vec2 screen_coordinates(vec2 world_pos) const;
  vec2 world_coordinates(vec2 screen_pos) const;
  rectangle screen_sizes() const;
  bool on_screen(vec2 world_pos) const;

  rectangle_points screen_bounds() const;
  Eigen::AlignedBox2f world_aabb() const;
  rectangle_points parallel_bounding_box_points() const;

 private:
  vec2 screen_center() const;
  void update_transforms();

  rectangle screen_;
  vec2 center_;
  float rotation_ = 0.0f;
  vec2 scale_ = {1.0f, 1.0f};

  Eigen::Matrix2f world_to_screen_ = Eigen::Matrix2f::Identity();
  Eigen::Matrix2f screen_to_world_ = Eigen::Matrix2f::Identity();
};
}  // namespace engine

#endif
