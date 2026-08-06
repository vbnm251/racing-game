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

struct raw_image {
  int width, height;
  unsigned char* pixels;
};
}  // namespace engine

#endif  // BASIC_TYPES_H