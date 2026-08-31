#ifndef RACING_TRACK_H
#define RACING_TRACK_H

#include <vector>

#include "utils/grid.h"
#include "render/render_system.h"
#include "track_config.h"

namespace racing_engine {

struct track_tile {
  config::surface_type surface;
  int width, height;
  render::texture_id texture_id;
};

class track {
public:
  track(const config::track_config &track_config, const config::tileset_config &tileset_config);
private:
  std::vector<core::static_grid<track_tile>> tile_layers_;
};

}  // namespace racing_engine

#endif  // RACING_TRACK_H
