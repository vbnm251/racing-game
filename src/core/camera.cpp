#include "camera.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace engine {

camera::camera(float screen_width, float screen_height)
    : screen_width_(screen_width), screen_height_(screen_height) {}

void camera::shift(vec2 shift_vec) { position_ += shift_vec; }

void camera::rotate(float angle) { rotation_ += angle; }

vec2 camera::get_world_coordinates(vec2 camera_pos) const {
  vec2 centered = {camera_pos.x() - screen_width_ / 2.0f, camera_pos.y() - screen_height_ / 2.0f};

  centered /= zoom_;

  const float rad = rotation_ * (static_cast<float>(std::numbers::pi) / 180.0f);
  const float cos_a = std::cos(rad);
  const float sin_a = std::sin(rad);
  vec2 rotated = {centered.x() * cos_a + centered.y() * sin_a,
                  -centered.x() * sin_a + centered.y() * cos_a};

  return rotated + position_;
}

vec2 camera::get_camera_coordinates(vec2 world_pos) const {
  vec2 relative = world_pos - position_;

  const float rad = rotation_ * (static_cast<float>(std::numbers::pi) / 180.0f);
  const float cos_a = std::cos(rad);
  const float sin_a = std::sin(rad);
  vec2 rotated = {relative.x() * cos_a - relative.y() * sin_a,
                  relative.x() * sin_a + relative.y() * cos_a};

  rotated *= zoom_;

  return {rotated.x() + screen_width_ / 2.0f, rotated.y() + screen_height_ / 2.0f};
}

float camera::world_width() const { return screen_width_ / zoom_; }

float camera::world_height() const { return screen_height_ / zoom_; }

bool camera::in_camera_field(vec2 world_pos, rectangle rect) const {
  const float half_w = world_width() / 2.0f;
  const float half_h = world_height() / 2.0f;

  const float diagonal = std::sqrt(half_w * half_w + half_h * half_h);

  const float dx = std::abs(world_pos.x() - position_.x());
  const float dy = std::abs(world_pos.y() - position_.y());

  return dx - rect.w / 2.0f <= diagonal && dy - rect.h / 2.0f <= diagonal;
}

bool camera::on_screen(vec2 camera_pos, rectangle rect) const {
  return camera_pos.x() + rect.w / 2.0f >= 0.0f &&
         camera_pos.x() - rect.w / 2.0f <= screen_width_ &&
         camera_pos.y() + rect.h / 2.0f >= 0.0f && camera_pos.y() - rect.h / 2.0f <= screen_height_;
}

float camera::zoom() const { return zoom_; }

void camera::set_zoom(float zoom) { zoom_ = std::max(0.01f, zoom); }

std::pair<position, rectangle> camera::get_bounding_box() const {
  return {position{position_.x(), position_.y(), rotation_},
          {.w = world_width(), .h = world_height()}};
}

vec4 camera::get_parallel_bounding_box() const {
  const float half_w = world_width() / 2.0f;
  const float half_h = world_height() / 2.0f;

  const vec2 corners[4] = {
      {-half_w, -half_h}, {half_w, -half_h}, {half_w, half_h}, {-half_w, half_h}};

  const float rad = rotation_ * (static_cast<float>(std::numbers::pi) / 180.0f);
  const float cos_a = std::cos(rad);
  const float sin_a = std::sin(rad);

  float min_x = std::numeric_limits<float>::max();
  float min_y = std::numeric_limits<float>::max();
  float max_x = std::numeric_limits<float>::lowest();
  float max_y = std::numeric_limits<float>::lowest();

  for (const auto& corner : corners) {
    const float rx = corner.x() * cos_a - corner.y() * sin_a + position_.x();
    const float ry = corner.x() * sin_a + corner.y() * cos_a + position_.y();
    min_x = std::min(min_x, rx);
    min_y = std::min(min_y, ry);
    max_x = std::max(max_x, rx);
    max_y = std::max(max_y, ry);
  }

  return {min_x, min_y, max_x, max_y};
}

}  // namespace engine