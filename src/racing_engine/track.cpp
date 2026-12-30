#include "track.h"

#include "units.h"

namespace racing_engine {

track::track(int tile_width_px, int tile_height_px, int map_w, int map_h)
    : tile_width_(engine::pixels_to_meters(tile_width_px)),
      tile_height_(engine::pixels_to_meters(tile_height_px)),
      map_width_(map_w),
      map_height_(map_h) {}

void track::add_tile(const config::tile& definition, render::texture_id texture) {
  const auto id = static_cast<std::size_t>(definition.id) + 1;
  if (tiles_.size() <= id) {
    tiles_.resize(id + 1, INVALID_TRACK_TILE);
  }
  tiles_[id] = {.surface = definition.surface,
                .texture_id = texture,
                .size = {.w = engine::pixels_to_meters(definition.width),
                         .h = engine::pixels_to_meters(definition.height)}};
}

const track_tile& track::get_tile(tile_id id) const {
  return id < tiles_.size() ? tiles_[id] : INVALID_TRACK_TILE;
}

// TODO: implement
surface_type track::get_surface_at(float x, float y) const {
  return surface_type::decoration;
}

bool track::add_layer(const config::tile_layer& layer, std::uint32_t first_gid) {
  if (first_gid == 0 || map_width_ <= 0 || map_height_ <= 0 || tile_width_ <= 0.0f ||
      tile_height_ <= 0.0f || layer.width != map_width_ || layer.height != map_height_ ||
      layer.data.size() != static_cast<std::size_t>(map_width_) * map_height_) {
    return false;
  }

  auto& grid =
      layers_.emplace_back(static_cast<std::size_t>(map_height_),
                           static_cast<std::size_t>(map_width_), tile_width_, tile_height_);
  for (std::size_t i = 0; i < layer.data.size(); ++i) {
    const auto raw = layer.data[i];
    const auto gid = config::strip_flags(raw);
    if (gid >= first_gid) {
      grid.get_cell(i) = {.id = gid - first_gid + 1, .flip_mask = config::extract_flags(raw)};
    }
  }
  return true;
}

float track::tile_width() const { return tile_width_; }

float track::tile_height() const { return tile_height_; }

int track::map_width() const { return map_width_; }

int track::map_height() const { return map_height_; }

float track::world_width() const { return static_cast<float>(map_width_) * tile_width_; }

float track::world_height() const { return static_cast<float>(map_height_) * tile_height_; }

}  // namespace racing_engine
