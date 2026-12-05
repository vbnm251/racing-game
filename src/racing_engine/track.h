#ifndef RACING_TRACK_H
#define RACING_TRACK_H

#include <vector>

#include "basic_types.h"
#include "render/render_types.h"
#include "track_config.h"
#include "utils/grid.h"

namespace racing_engine {

using surface_type = config::surface_type;

struct track_tile {
  surface_type surface;
  render::texture_id texture_id;
};

inline constexpr track_tile INVALID_TRACK_TILE = {surface_type::decoration,
                                                  render::INVALID_TEXTURE_ID};
using tile_id = uint32_t;

struct tile {
  tile_id id;
  uint8_t flip_mask;
};

class track {
 public:
  track() {
    // we want tiles to be 1-indexed
    tiles_.push_back(INVALID_TRACK_TILE);
  }

  track(int tile_w, int tile_h, int map_w, int map_h);

  void add_tile(surface_type surface, render::texture_id texture);
  const track_tile& get_tile(tile_id id) const;

  // TODO: manage static objects scattered around the map

  surface_type get_surface_at(float x, float y) const;

  // todo: осталось написать
  void add_layer(const std::vector<tile>& tiles);

  // dimensions
  int tile_width() const;
  int tile_height() const;
  int map_width() const;   // in tiles
  int map_height() const;  // in tiles
  float world_width() const;
  float world_height() const;

 private:
  int tile_width_ = 0;
  int tile_height_ = 0;

  // todo: we store that data multiple times (it's already stored in each layer)
  int map_width_ = 0;   // in tiles
  int map_height_ = 0;  // in tiles

  std::vector<track_tile> tiles_;

  // tile grid layers
  std::vector<engine::static_grid<tile>> layers_;
};

}  // namespace racing_engine

#endif  // RACING_TRACK_H
