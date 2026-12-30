#ifndef RACING_TRACK_H
#define RACING_TRACK_H

#include <span>
#include <vector>

#include "basic_types.h"
#include "render/render_types.h"
#include "track_config.h"
#include "utils/grid.h"

namespace racing_engine {

using surface_type = config::surface_type;

struct track_tile {
  surface_type surface = config::DEFAULT_SURFACE;
  render::texture_id texture_id = render::INVALID_TEXTURE_ID;
  engine::rectangle size{};
};

inline constexpr track_tile INVALID_TRACK_TILE{};
using tile_id = std::uint32_t;

struct tile {
  tile_id id = 0;
  std::uint8_t flip_mask = 0;
};

class track {
 public:
  track() = default;
  track(int tile_width_px, int tile_height_px, int map_w, int map_h);

  void add_tile(const config::tile& definition, render::texture_id texture);
  const track_tile& get_tile(tile_id id) const;

  // TODO: manage static objects scattered around the map

  surface_type get_surface_at(float x, float y) const;

  bool add_layer(const config::tile_layer& layer, std::uint32_t first_gid);
  std::span<const engine::static_grid<tile>> layers() const { return layers_; }

  template <typename Visitor>
  void for_each_tile(Visitor visit) const {
    for (const auto& layer : layers_) {
      for (std::size_t row = 0; row < layer.rows(); ++row) {
        for (std::size_t col = 0; col < layer.cols(); ++col) {
          const auto& cell = layer.get_cell(row * layer.cols() + col);
          if (cell.id == 0) {
            continue;
          }
          const auto& image = get_tile(cell.id);
          if (image.texture_id == render::INVALID_TEXTURE_ID) {
            continue;
          }
          // in Tiled, images are anchored to the bottom left of the cell
          const engine::vec2 center{
              static_cast<float>(col) * layer.cell_width() + image.size.w * 0.5f,
              static_cast<float>(row + 1) * layer.cell_height() - image.size.h * 0.5f};
          visit(center, image, cell.flip_mask);
        }
      }
    }
  }

  // tile and world dimensions are in meters
  float tile_width() const;
  float tile_height() const;
  int map_width() const;   // in tiles
  int map_height() const;  // in tiles
  float world_width() const;
  float world_height() const;

 private:
  float tile_width_ = 0.0f;
  float tile_height_ = 0.0f;

  // todo: we store that data multiple times (it's already stored in each layer)
  int map_width_ = 0;   // in tiles
  int map_height_ = 0;  // in tiles

  // slot 0 is reserved for empty cells
  // local tile ID n maps to slot n + 1
  std::vector<track_tile> tiles_{INVALID_TRACK_TILE};

  // tile grid layers
  std::vector<engine::static_grid<tile>> layers_;
};

}  // namespace racing_engine

#endif  // RACING_TRACK_H
