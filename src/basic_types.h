#ifndef BASIC_TYPES_H
#define BASIC_TYPES_H

#include <Eigen/Core>
#include <string>

namespace engine {
using vec2 = Eigen::Vector2f;
using vec3 = Eigen::Vector3f;
using vec4 = Eigen::Vector4f;

using raw_coordinates = vec2;
// x and y in meters, z in radians clockwise from the positive x axis
using position = vec3;

using error_message = std::string;

struct rectangle {
  float w;
  float h;
};

using rectangle_points = Eigen::Matrix<float, 2, 4>;

// columns are ordered top left, bottom left, bottom right, top right
// screen y increases downwards
inline rectangle_points points_by_corners(vec2 top_left, vec2 bottom_right) {
  return rectangle_points{{top_left.x(), top_left.x(), bottom_right.x(), bottom_right.x()},
                          {top_left.y(), bottom_right.y(), bottom_right.y(), top_left.y()}};
}

inline rectangle_points points_by_top_bottom_corner(rectangle rect, vec2 corner = {0.0f, 0.0f}) {
  return points_by_corners(corner, corner + vec2{rect.w, rect.h});
}

inline rectangle_points points_by_center(rectangle rect, vec2 center = {0.0f, 0.0f}) {
  const vec2 half_size{rect.w * 0.5f, rect.h * 0.5f};
  return points_by_corners(center - half_size, center + half_size);
}

struct raw_image {
  int width, height;
  unsigned char* pixels;
};
}  // namespace engine

#endif  // BASIC_TYPES_H
