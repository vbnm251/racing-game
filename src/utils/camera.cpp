#include "camera.h"

#include <cassert>
#include <cmath>
#include <numbers>

namespace engine {

camera::camera(float screen_width, float screen_height)
    : screen_{.w = screen_width, .h = screen_height}, center_(screen_center()) {
  assert(std::isfinite(screen_width) && screen_width > 0.0f);
  assert(std::isfinite(screen_height) && screen_height > 0.0f);
}

camera camera::create(float screen_width, float screen_height) {
  return {screen_width, screen_height};
}

vec2 camera::screen_center() const { return {screen_.w * 0.5f, screen_.h * 0.5f}; }

void camera::set_center(vec2 world_pos) {
  assert(world_pos.allFinite());
  center_ = world_pos;
}

void camera::shift(vec2 delta) { set_center(center_ + delta); }

vec2 camera::center() const { return center_; }
vec2 camera::translation() const { return center_ - screen_center(); }

void camera::rotate(float rad) {
  assert(std::isfinite(rad));
  const float angle = rotation_ + rad;
  if (std::isfinite(angle)) {
    rotation_ = angle;
    update_transforms();
  }
}

float camera::rotation() const { return rotation_; }

float camera::rotation_degrees() const { return rotation_ * (180.0f / std::numbers::pi_v<float>); }

void camera::zoom(float factor) { zoom(factor, factor); }

void camera::zoom(float x_factor, float y_factor) {
  const vec2 new_scale = scale_.cwiseProduct(vec2{x_factor, y_factor});
  if (!new_scale.allFinite() || new_scale.minCoeff() <= 0.0f) {
    return;
  }

  // all screen corners must map to finite world coordinates at any rotation
  if (!(new_scale.cwiseInverse() * screen_center().norm()).allFinite()) {
    return;
  }
  scale_ = new_scale;
  update_transforms();
}

vec2 camera::scale() const { return scale_; }

void camera::update_transforms() {
  const Eigen::Matrix2f rotation = Eigen::Rotation2Df(-rotation_).toRotationMatrix();
  world_to_screen_ = rotation * scale_.asDiagonal();
  screen_to_world_ = scale_.cwiseInverse().asDiagonal() * rotation.transpose();
}

vec2 camera::screen_coordinates(vec2 world_pos) const {
  return screen_center() + world_to_screen_ * (world_pos - center_);
}

vec2 camera::world_coordinates(vec2 screen_pos) const {
  return center_ + screen_to_world_ * (screen_pos - screen_center());
}

rectangle camera::screen_sizes() const { return screen_; }

bool camera::on_screen(vec2 world_pos) const {
  const vec2 point = screen_coordinates(world_pos);
  return point.x() >= 0.0f && point.x() < screen_.w && point.y() >= 0.0f && point.y() < screen_.h;
}

rectangle_points camera::screen_bounds() const {
  return (screen_to_world_ * points_by_center(screen_)).colwise() + center_;
}

Eigen::AlignedBox2f camera::world_aabb() const {
  const rectangle_points corners = screen_bounds();
  return {corners.rowwise().minCoeff(), corners.rowwise().maxCoeff()};
}

rectangle_points camera::parallel_bounding_box_points() const {
  const auto bounds = world_aabb();
  return points_by_corners(bounds.min(), bounds.max());
}

}  // namespace engine
