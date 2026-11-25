#ifndef CAMERA_H
#define CAMERA_H

#include <Eigen/Eigen>

#include "basic_types.h"

namespace eigen = Eigen;

namespace engine {
class camera {
 public:
  camera() = delete;
  camera(float screen_width, float screen_height);
  camera(const camera&) = default;
  camera& operator=(const camera&) = default;
  camera(camera&&) = default;
  camera& operator=(camera&&) = default;
  ~camera() = default;

  static camera create(float screen_width, float screen_height);

  void shift(vec2 shift_vec);
  void rotate(float angle);
  void zoom(float factor);
  void zoom(float x_factor, float y_factor);

  vec2 translation() const;
  float rotation() const;
  vec2 scale() const;

  vec2 screen_coordinates(vec2 world_pos) const;
  vec2 world_coordinates(vec2 screen_pos) const;

  // without zoom
  rectangle screen_sizes() const;

  bool on_screen(vec2 world_coordinates) const;

  engine::rectangle_points screen_bounds() const;
  engine::rectangle_points parallel_bounding_box_points() const;

 private:
  // matrix which transform word absolute coordinates into real screen coordinates after camera
  // transformations
  eigen::Affine2f transform_;

  float rotation_ = 0.0f;
  vec2 scale_ = {1.0f, 1.0f};

  // caching inverse_matrix
  mutable bool inverse_correct_ = false;
  mutable eigen::Affine2f inverse_transform_;

  // screen width and height
  engine::rectangle screen_;

  bool in_camera_field(vec2 screen_coord) const;
};
}  // namespace engine

#endif