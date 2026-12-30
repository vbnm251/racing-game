#ifndef RACING_TRACK_CONFIG_H
#define RACING_TRACK_CONFIG_H

#include <cstdint>
#include <expected>
#include <string>
#include <vector>

#include "basic_types.h"

namespace config {

enum class surface_type : std::uint8_t {
  track,
  curb,
  grass,
  sand,
  barrier,
  decoration,
};

inline constexpr auto DEFAULT_SURFACE = surface_type::decoration;

inline constexpr std::uint32_t FLIPPED_HORIZONTALLY = 0x80000000u;
inline constexpr std::uint32_t FLIPPED_VERTICALLY = 0x40000000u;
inline constexpr std::uint32_t FLIPPED_DIAGONALLY = 0x20000000u;
inline constexpr std::uint32_t GID_FLAGS_MASK = 0xF0000000u;

struct tile {
  std::uint32_t id;
  std::string image_path;
  int width;
  int height;
  surface_type surface;
};

struct tileset_config {
  std::string name;
  int tile_count;
  std::vector<tile> tiles;

  static std::expected<tileset_config, engine::error_message> load(const std::string& json_str);
};

struct tile_layer {
  int id;
  std::string name;
  int width;
  int height;
  std::vector<std::uint32_t> data;
};

struct map_object {
  int id;
  std::uint32_t gid;
  float x, y;
  float width, height;
  float rotation;  // radians
  std::string name;
};

struct object_layer {
  int id;
  std::string name;
  std::vector<map_object> objects;
};

struct track_config {
  int map_width;
  int map_height;
  int tile_width;
  int tile_height;
  std::uint32_t first_gid;

  std::string tileset_source;

  std::vector<tile_layer> tile_layers;
  std::vector<object_layer> object_layers;

  static std::expected<track_config, engine::error_message> load(const std::string& json_str);

  // TODO: convenient access methods
};

inline bool flip_h(std::uint8_t gid_flags) { return (gid_flags & 1u) != 0; }

inline bool flip_v(std::uint8_t gid_flags) { return (gid_flags & 2u) != 0; }

inline bool flip_d(std::uint8_t gid_flags) { return (gid_flags & 4u) != 0; }

inline std::uint8_t extract_flags(std::uint32_t raw_gid) {
  return static_cast<std::uint8_t>(((raw_gid & FLIPPED_HORIZONTALLY) != 0 ? 1u : 0u) |
                                   ((raw_gid & FLIPPED_VERTICALLY) != 0 ? 2u : 0u) |
                                   ((raw_gid & FLIPPED_DIAGONALLY) != 0 ? 4u : 0u));
}

inline std::uint32_t strip_flags(std::uint32_t raw_gid) { return raw_gid & ~GID_FLAGS_MASK; }

}  // namespace config

#endif  // RACING_TRACK_CONFIG_H
