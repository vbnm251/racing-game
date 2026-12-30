#include <gtest/gtest.h>

#include <fstream>
#include <iterator>
#include <numbers>
#include <string>

#include "logging_system.h"
#include "racing_engine/track.h"

namespace {

std::string read_asset(const std::string& path) {
  std::ifstream input(RACING_ASSETS_DIR + path);
  EXPECT_TRUE(input.is_open()) << path;
  return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
}

TEST(Track, RectangularLayerIsRowMajor) {
  racing_engine::track track(10, 20, 3, 2);
  const config::tile_layer layer{.width = 3, .height = 2, .data = {11, 12, 13, 14, 15, 16}};
  ASSERT_TRUE(track.add_layer(layer, 11));
  const auto& grid = track.layers().front();
  ASSERT_EQ(grid.rows(), 2u);
  ASSERT_EQ(grid.cols(), 3u);
  EXPECT_FLOAT_EQ(grid.cell_width(), 0.25f);
  EXPECT_FLOAT_EQ(grid.cell_height(), 0.5f);
  for (std::size_t i = 0; i < layer.data.size(); ++i) {
    const float x = (static_cast<float>(i % 3) + 0.5f) * grid.cell_width();
    const auto row = i / 3;
    const float y = (static_cast<float>(row) + 0.5f) * grid.cell_height();
    EXPECT_EQ(grid.get_cell(i).id, i + 1);
    EXPECT_EQ(&grid.get_cell(x, y), &grid.get_cell(i));
  }
}

TEST(Track, RejectsInconsistentLayerDimensions) {
  racing_engine::track track(10, 20, 3, 2);
  EXPECT_FALSE(track.add_layer({1, "short", 3, 2, {1, 2, 3}}, 1));
  EXPECT_FALSE(track.add_layer({2, "transposed", 2, 3, {1, 2, 3, 4, 5, 6}}, 1));
  EXPECT_TRUE(track.layers().empty());
}

TEST(Track, AllFlipCombinationsSurviveLoading) {
  racing_engine::track track(16, 16, 8, 1);
  const config::tile_layer layer{.width = 8,
                                 .height = 1,
                                 .data = {0x00000033u, 0x80000033u, 0x40000033u, 0xC0000033u,
                                          0x20000033u, 0xA0000033u, 0x60000033u, 0xE0000033u}};
  ASSERT_TRUE(track.add_layer(layer, 1));
  for (std::size_t mask = 0; mask < layer.data.size(); ++mask) {
    const auto& cell = track.layers().front().get_cell(mask);
    EXPECT_EQ(cell.id, 0x33u);
    EXPECT_EQ(cell.flip_mask, mask);
    EXPECT_EQ(config::flip_h(cell.flip_mask), (mask & 1u) != 0);
    EXPECT_EQ(config::flip_v(cell.flip_mask), (mask & 2u) != 0);
    EXPECT_EQ(config::flip_d(cell.flip_mask), (mask & 4u) != 0);
  }
  EXPECT_EQ(config::strip_flags(0xF0000033u), 0x33u);
}

TEST(Track, UsesLocalIdsAndSkipsMissingTextures) {
  racing_engine::track track(10, 20, 6, 1);
  track.add_tile({.id = 2, .width = 18, .height = 30, .surface = config::surface_type::track}, 0);
  track.add_tile({.id = 0, .width = 10, .height = 20, .surface = config::surface_type::grass},
                 render::INVALID_TEXTURE_ID);
  ASSERT_TRUE(track.add_layer({1, "test", 6, 1, {0, 9, 10, 11, 0xA000000Cu, 13}}, 10));

  int count = 0;
  track.for_each_tile(
      [&](engine::vec2 center, const racing_engine::track_tile& image, std::uint8_t flags) {
        ++count;
        EXPECT_EQ(image.texture_id, 0);
        EXPECT_FLOAT_EQ(center.x(), 1.225f);
        EXPECT_FLOAT_EQ(center.y(), 0.125f);
        EXPECT_EQ(flags, 5u);
      });
  EXPECT_EQ(count, 1);
}

TEST(Track, FirstTrackHasContinuousStartAndOrderedLayers) {
  engine::logging_system::init();
  const auto map = config::track_config::load(read_asset("first-track.tmj"));
  ASSERT_TRUE(map) << map.error();
  const auto set = config::tileset_config::load(read_asset(map->tileset_source));
  ASSERT_TRUE(set) << set.error();
  racing_engine::track track(map->tile_width, map->tile_height, map->map_width, map->map_height);
  EXPECT_EQ(track.map_width(), 30);
  EXPECT_EQ(track.map_height(), 30);
  EXPECT_FLOAT_EQ(track.tile_width(), 12.8f);
  EXPECT_FLOAT_EQ(track.tile_height(), 12.8f);
  EXPECT_FLOAT_EQ(track.world_width(), 384.0f);
  EXPECT_FLOAT_EQ(track.world_height(), 384.0f);

  // use tileset indices as texture IDs so the test can run without SDL
  for (std::size_t i = 0; i < set->tiles.size(); ++i) {
    track.add_tile(set->tiles[i], static_cast<render::texture_id>(i));
  }
  for (const auto& layer : map->tile_layers) {
    ASSERT_TRUE(track.add_layer(layer, map->first_gid));
  }
  ASSERT_EQ(track.layers().size(), 2u);
  EXPECT_EQ(track.get_tile(0).texture_id, render::INVALID_TEXTURE_ID);
  const auto grass = track.get_tile(70).texture_id;
  const auto barrier = track.get_tile(71).texture_id;
  ASSERT_LT(grass, set->tiles.size());
  ASSERT_LT(barrier, set->tiles.size());
  EXPECT_EQ(set->tiles[grass].image_path, "track_assets/grass2.png");
  EXPECT_EQ(set->tiles[barrier].image_path, "track_assets/barrier.png");
  EXPECT_EQ(track.layers()[1].get_cell(16 * 30 + 6).id, 0u);

  std::size_t count = 0;
  std::size_t starts = 0;
  track.for_each_tile(
      [&](engine::vec2 center, const racing_engine::track_tile& image, std::uint8_t) {
        ASSERT_LT(image.texture_id, set->tiles.size());
        EXPECT_EQ(image.texture_id == grass, count < 900);
        ++count;
        if (set->tiles[image.texture_id].image_path == "track_assets/roadStartPositions.png") {
          EXPECT_FLOAT_EQ(image.size.w, 12.8f);
          EXPECT_FLOAT_EQ(image.size.h, 25.6f);
          EXPECT_FLOAT_EQ(center.x(), 83.2f);
          EXPECT_FLOAT_EQ(center.y() - image.size.h * 0.5f, starts == 0 ? 179.2f : 204.8f);
          EXPECT_FLOAT_EQ(center.y() + image.size.h * 0.5f, starts == 0 ? 204.8f : 230.4f);
          ++starts;
        }
      });
  EXPECT_EQ(count, 949u);
  EXPECT_EQ(starts, 2u);
}

TEST(Track, ConvertsObjectRotationToRadiansOnce) {
  engine::logging_system::init();
  const auto map = config::track_config::load(R"({
    "tilesets": [{"firstgid": 1, "source": "tiles.tsj"}],
    "layers": [{"type": "objectgroup", "objects": [{"rotation": -90}, {"rotation": 180}]}]
  })");
  ASSERT_TRUE(map) << map.error();
  ASSERT_EQ(map->object_layers.size(), 1u);
  const auto& objects = map->object_layers.front().objects;
  ASSERT_EQ(objects.size(), 2u);
  EXPECT_FLOAT_EQ(objects[0].rotation, -std::numbers::pi_v<float> * 0.5f);
  EXPECT_FLOAT_EQ(objects[1].rotation, std::numbers::pi_v<float>);
}

}  // namespace
