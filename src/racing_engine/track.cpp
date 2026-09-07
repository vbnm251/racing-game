#include "track.h"

namespace racing_engine {

track::track(int tile_w, int tile_h, int map_w, int map_h)
    : tile_width_(tile_w), tile_height_(tile_h), map_width_(map_w), map_height_(map_h) {}

void track::add_tile(surface_type surface, render::texture_id texture) {
  track_tile tile = {surface, texture};
  tiles_.push_back({surface, texture});
}

const track_tile& track::get_tile(tile_id id) const { return tiles_[id]; }

surface_type track::get_surface_at(float x, float y) const {
  // todo
  return surface_type::decoration;
}

void track::add_layer(const std::vector<tile>& tiles) {
  layers_.push_back(
      engine::static_grid<tile>(map_width(), map_height(), tile_width(), tile_height()));
  for (std::size_t i = 0; i < tiles.size(); ++i) {
    layers_.back().get_cell(i) = tiles[i];
  }
}

int track::tile_width() const { return tile_width_; }

int track::tile_height() const { return tile_height_; }

int track::map_width() const { return map_width_; }

int track::map_height() const { return map_height_; }

float track::world_width() const { return map_width() * tile_width(); }

float track::world_height() const { return map_height() * tile_height(); }

}  // namespace racing_engine