#ifndef BASIC_TYPES_H
#define BASIC_TYPES_H

#include <Eigen/Core>

namespace engine {
using vec2 = Eigen::Vector2f;
using vec3 = Eigen::Vector3f;
using vec4 = Eigen::Vector4f;

using raw_coordinates = vec2;
using position = vec3;

using error_message = std::string;

struct rectangle {
  float w;
  float h;
};

using rectangle_points = Eigen::Matrix<float, 2, 4>;

// points are returned clockwise starting from top bottom corner
inline rectangle_points points_by_top_bottom_corner(rectangle rect,
                                                        vec2 corner = {0.0f, 0.0f}) {
  return rectangle_points{{corner.x(), corner.y()},
          {corner.x(), corner.y() + rect.h},
          {corner.x() + rect.w, corner.y() + rect.h},
          {corner.x() + rect.w, corner.y()}};
}

// points are returned clockwise starting from top bottom corner
inline rectangle_points points_by_center(rectangle rect, vec2 center = {0.0f, 0.0f}) {
  return points_by_top_bottom_corner(rect,
                                         {center.x() - rect.w * 0.5f, center.y() - rect.h * 0.5f});
}

struct raw_image {
  int width, height;
  unsigned char* pixels;
};
}  // namespace engine

#endif  // BASIC_TYPES_H