#include "camera.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace engine {

camera::camera(float screen_width, float screen_height)
    : screen_{.w = screen_width, .h = screen_height}, transform_(eigen::Affine2f::Identity()) {}

camera camera::create(float screen_width, float screen_height) {
  return camera(screen_width, screen_height);
}

void camera::shift(vec2 shift_vec) {
  transform_.translate(shift_vec);
  inverse_correct_ = false;
}

void camera::rotate(float angle) {
  transform_.rotate(angle);
  inverse_correct_ = false;
  rotation_ += angle;
}

void camera::zoom(float factor) { zoom(factor, factor); }

void camera::zoom(float x_factor, float y_factor) {
  const vec2 new_scale{x_factor, y_factor};

  transform_.scale(new_scale);
  inverse_correct_ = false;
  scale_ = scale_.cwiseProduct(new_scale);
}
vec2 camera::translation() const { return transform_.translation(); }
float camera::rotation() const { return rotation_; }
vec2 camera::scale() const { return scale_; }

vec2 camera::screen_coordinates(vec2 world_pos) const { return transform_ * world_pos; }
vec2 camera::world_coordinates(vec2 screen_pos) const {
  if (!inverse_correct_) {
    inverse_transform_ = transform_.inverse();
    inverse_correct_ = true;
  }
  return inverse_transform_ * screen_pos;
}

rectangle camera::screen_sizes() const { return screen_; }

bool camera::on_screen(vec2 world_coordinates) const {
  return in_camera_field(screen_coordinates(world_coordinates));
}

engine::rectangle_points camera::screen_bounds() const {
  const auto screen_bounding_box = points_by_top_bottom_corner(screen_sizes());
  return transform_ * screen_bounding_box;
}
engine::rectangle_points camera::parallel_bounding_box_points() const {
  const auto screen_bounding_box = screen_bounds();

  const vec2 min_vec = screen_bounding_box.rowwise().minCoeff();
  const vec2 max_vec = screen_bounding_box.rowwise().maxCoeff();

  return rectangle_points{
    {min_vec.x(), min_vec.y()},
    {min_vec.x(), max_vec.y()},
    {max_vec.x(), max_vec.y()},
    {max_vec.x(), min_vec.y()},
  };
}

bool camera::in_camera_field(vec2 screen_coord) const {
  return screen_coord.x() <= screen_sizes().w && screen_coord.y() <= screen_sizes().h;
}

}  // namespace engine