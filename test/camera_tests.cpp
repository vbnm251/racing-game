#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <numbers>
#include <utility>

#include "utils/camera.h"

TEST(Camera, Construction) {
  engine::camera cam(800.0f, 600.0f);

  EXPECT_FLOAT_EQ(cam.screen_sizes().w, 800.0f);
  EXPECT_FLOAT_EQ(cam.screen_sizes().h, 600.0f);
  EXPECT_FLOAT_EQ(cam.center().x(), 400.0f);
  EXPECT_FLOAT_EQ(cam.center().y(), 300.0f);
  EXPECT_FLOAT_EQ(cam.rotation(), 0.0f);
  EXPECT_FLOAT_EQ(cam.scale().x(), 1.0f);
  EXPECT_FLOAT_EQ(cam.scale().y(), 1.0f);
  EXPECT_FLOAT_EQ(cam.translation().x(), 0.0f);
  EXPECT_FLOAT_EQ(cam.translation().y(), 0.0f);
}

TEST(Camera, Shift) {
  engine::camera cam(800.0f, 600.0f);

  cam.shift({10.0f, 20.0f});

  EXPECT_FLOAT_EQ(cam.translation().x(), 10.0f);
  EXPECT_FLOAT_EQ(cam.translation().y(), 20.0f);
}

TEST(Camera, ShiftAccumulates) {
  engine::camera cam(800.0f, 600.0f);

  cam.shift({5.0f, 3.0f});
  cam.shift({7.0f, 2.0f});

  EXPECT_FLOAT_EQ(cam.translation().x(), 12.0f);
  EXPECT_FLOAT_EQ(cam.translation().y(), 5.0f);
}

TEST(Camera, Rotate) {
  engine::camera cam(800.0f, 600.0f);
  float angle = std::numbers::pi_v<float> / 4.0f;

  cam.rotate(angle);

  EXPECT_FLOAT_EQ(cam.rotation(), angle);
  EXPECT_FLOAT_EQ(cam.rotation_degrees(), 45.0f);
}

TEST(Camera, RotateAccumulates) {
  engine::camera cam(800.0f, 600.0f);
  float a1 = std::numbers::pi_v<float> / 6.0f;
  float a2 = std::numbers::pi_v<float> / 3.0f;

  cam.rotate(a1);
  cam.rotate(a2);

  EXPECT_FLOAT_EQ(cam.rotation(), a1 + a2);
  EXPECT_FLOAT_EQ(cam.rotation_degrees(), 90.0f);
}

TEST(Camera, UniformZoom) {
  engine::camera cam(800.0f, 600.0f);

  cam.zoom(2.0f);

  EXPECT_FLOAT_EQ(cam.scale().x(), 2.0f);
  EXPECT_FLOAT_EQ(cam.scale().y(), 2.0f);
}

TEST(Camera, NonUniformZoom) {
  engine::camera cam(800.0f, 600.0f);

  cam.zoom(2.0f, 3.0f);

  EXPECT_FLOAT_EQ(cam.scale().x(), 2.0f);
  EXPECT_FLOAT_EQ(cam.scale().y(), 3.0f);
}

TEST(Camera, ZoomAccumulates) {
  engine::camera cam(800.0f, 600.0f);

  cam.zoom(2.0f);
  cam.zoom(3.0f);

  EXPECT_FLOAT_EQ(cam.scale().x(), 6.0f);
  EXPECT_FLOAT_EQ(cam.scale().y(), 6.0f);
}

TEST(Camera, IdentityTransform) {
  engine::camera cam(800.0f, 600.0f);
  engine::vec2 pos{100.0f, 200.0f};

  engine::vec2 screen = cam.screen_coordinates(pos);

  EXPECT_FLOAT_EQ(screen.x(), 100.0f);
  EXPECT_FLOAT_EQ(screen.y(), 200.0f);
}

TEST(Camera, ShiftTransform) {
  engine::camera cam(800.0f, 600.0f);
  cam.shift({50.0f, 30.0f});

  engine::vec2 screen = cam.screen_coordinates({0.0f, 0.0f});

  EXPECT_FLOAT_EQ(screen.x(), -50.0f);
  EXPECT_FLOAT_EQ(screen.y(), -30.0f);
}

TEST(Camera, ZoomTransform) {
  engine::camera cam(800.0f, 600.0f);
  cam.zoom(2.0f);

  engine::vec2 screen = cam.screen_coordinates({410.0f, 320.0f});

  EXPECT_FLOAT_EQ(screen.x(), 420.0f);
  EXPECT_FLOAT_EQ(screen.y(), 340.0f);
}

TEST(Camera, WorldCoordinatesInverse) {
  engine::camera cam(800.0f, 600.0f);
  cam.shift({50.0f, 30.0f});
  cam.zoom(2.0f);

  engine::vec2 world{10.0f, 20.0f};
  engine::vec2 screen = cam.screen_coordinates(world);
  engine::vec2 back = cam.world_coordinates(screen);

  EXPECT_NEAR(back.x(), world.x(), 1e-4f);
  EXPECT_NEAR(back.y(), world.y(), 1e-4f);
}

TEST(Camera, WorldCoordinatesInverseWithRotation) {
  engine::camera cam(800.0f, 600.0f);
  cam.shift({100.0f, 50.0f});
  cam.rotate(std::numbers::pi_v<float> / 3.0f);
  cam.zoom(1.5f);

  engine::vec2 world{30.0f, 40.0f};
  engine::vec2 screen = cam.screen_coordinates(world);
  engine::vec2 back = cam.world_coordinates(screen);

  EXPECT_NEAR(back.x(), world.x(), 1e-4f);
  EXPECT_NEAR(back.y(), world.y(), 1e-4f);
}

TEST(Camera, OnScreenOriginVisible) {
  engine::camera cam(800.0f, 600.0f);

  EXPECT_TRUE(cam.on_screen({0.0f, 0.0f}));
  EXPECT_TRUE(cam.on_screen({400.0f, 300.0f}));
}

TEST(Camera, OnScreenOutOfBounds) {
  engine::camera cam(800.0f, 600.0f);

  EXPECT_FALSE(cam.on_screen({-1.0f, 300.0f}));
  EXPECT_FALSE(cam.on_screen({400.0f, -1.0f}));
  EXPECT_FALSE(cam.on_screen({800.0f, 300.0f}));
  EXPECT_FALSE(cam.on_screen({400.0f, 600.0f}));
  EXPECT_FALSE(cam.on_screen({900.0f, 300.0f}));
  EXPECT_FALSE(cam.on_screen({400.0f, 700.0f}));
}

TEST(Camera, CopySemantics) {
  engine::camera cam(800.0f, 600.0f);
  cam.shift({10.0f, 20.0f});
  cam.zoom(2.0f);

  engine::camera copy = cam;

  EXPECT_FLOAT_EQ(copy.translation().x(), 10.0f);
  EXPECT_FLOAT_EQ(copy.translation().y(), 20.0f);
  EXPECT_FLOAT_EQ(copy.scale().x(), 2.0f);
  EXPECT_FLOAT_EQ(copy.scale().y(), 2.0f);
}

TEST(Camera, MoveSemantics) {
  engine::camera cam(800.0f, 600.0f);
  cam.shift({10.0f, 20.0f});
  cam.zoom(3.0f);

  engine::camera moved = std::move(cam);

  EXPECT_FLOAT_EQ(moved.translation().x(), 10.0f);
  EXPECT_FLOAT_EQ(moved.translation().y(), 20.0f);
  EXPECT_FLOAT_EQ(moved.scale().x(), 3.0f);
}

TEST(Camera, RotateScreenCoordinates) {
  engine::camera cam(800.0f, 600.0f);
  cam.rotate(std::numbers::pi_v<float> / 2.0f);

  engine::vec2 screen = cam.screen_coordinates({401.0f, 300.0f});

  EXPECT_NEAR(screen.x(), 400.0f, 1e-5f);
  EXPECT_NEAR(screen.y(), 299.0f, 1e-5f);
}

TEST(Camera, TrackCenterStaysFixedDuringRotationAndZoom) {
  engine::camera cam(800.0f, 600.0f);
  const engine::vec2 start{3328.0f, 8192.0f};
  const engine::vec2 middle{400.0f, 300.0f};
  cam.set_center(start);
  cam.rotate(std::numbers::pi_v<float> / 4.0f);
  cam.zoom(2.0f, 3.0f);

  EXPECT_EQ(cam.screen_coordinates(start), middle);
  EXPECT_EQ(cam.world_coordinates(middle), start);
  cam.shift({100.0f, -25.0f});
  EXPECT_EQ(cam.world_coordinates(middle), engine::vec2(3428.0f, 8167.0f));
}

TEST(Camera, TransformDependsOnlyOnCameraState) {
  engine::camera first(800.0f, 600.0f);
  engine::camera second(800.0f, 600.0f);
  constexpr float angle = std::numbers::pi_v<float> / 4.0f;
  first.shift({10.0f, 20.0f});
  first.zoom(2.0f, 1.0f);
  first.rotate(angle);
  second.rotate(angle);
  second.zoom(2.0f, 1.0f);
  second.shift({10.0f, 20.0f});

  EXPECT_EQ(first.screen_bounds(), second.screen_bounds());
  EXPECT_EQ(first.translation(), engine::vec2(10.0f, 20.0f));
  const engine::vec2 middle{400.0f, 300.0f};
  const engine::vec2 x = first.screen_coordinates({411.0f, 320.0f}) - middle;
  const engine::vec2 y = first.screen_coordinates({410.0f, 321.0f}) - middle;
  EXPECT_NEAR(x.norm(), 2.0f, 1e-4f);
  EXPECT_NEAR(y.norm(), 1.0f, 1e-4f);
  EXPECT_NEAR(x.dot(y), 0.0f, 1e-4f);
}

TEST(Camera, ScreenBoundsUseWorldCoordinates) {
  engine::camera cam(800.0f, 600.0f);
  cam.set_center({3328.0f, 8192.0f});
  cam.zoom(2.0f, 3.0f);
  const engine::rectangle_points expected{{3128.0f, 3128.0f, 3528.0f, 3528.0f},
                                          {8092.0f, 8292.0f, 8292.0f, 8092.0f}};

  EXPECT_EQ(cam.screen_bounds(), expected);
  EXPECT_EQ(cam.parallel_bounding_box_points(), expected);
  EXPECT_TRUE(cam.on_screen({3128.0f, 8092.0f}));
  EXPECT_FALSE(cam.on_screen({3528.0f, 8192.0f}));
  EXPECT_FALSE(cam.on_screen({3328.0f, 8292.0f}));
}

TEST(Camera, RotatedBoundsAndWorldAabb) {
  engine::camera cam(6.0f, 8.0f);
  cam.set_center({-4.0f, 8.0f});
  cam.rotate(std::numbers::pi_v<float> / 4.0f);
  cam.zoom(2.0f, 1.0f);

  const auto corners = cam.screen_bounds();
  const auto screen = engine::points_by_top_bottom_corner(cam.screen_sizes());
  for (Eigen::Index i = 0; i < corners.cols(); ++i) {
    EXPECT_NEAR((cam.screen_coordinates(corners.col(i)) - screen.col(i)).norm(), 0.0f, 1e-5f);
    EXPECT_NEAR((cam.world_coordinates(screen.col(i)) - corners.col(i)).norm(), 0.0f, 1e-5f);
  }

  const auto box = cam.world_aabb();
  const float extent = 7.0f / std::numbers::sqrt2_v<float>;
  EXPECT_NEAR(box.min().x(), -4.0f - extent / 2.0f, 1e-5f);
  EXPECT_NEAR(box.max().x(), -4.0f + extent / 2.0f, 1e-5f);
  EXPECT_NEAR(box.min().y(), 8.0f - extent, 1e-5f);
  EXPECT_NEAR(box.max().y(), 8.0f + extent, 1e-5f);
  EXPECT_FALSE(cam.on_screen(box.min()));
}

TEST(Camera, InvalidZoomLeavesBothAxesUnchanged) {
  engine::camera cam(800.0f, 600.0f);
  cam.zoom(2.0f, 3.0f);
  const auto original = cam.screen_bounds();
  cam.zoom(0.0f);
  cam.zoom(2.0f, -1.0f);
  cam.zoom(std::numeric_limits<float>::infinity(), 2.0f);
  cam.zoom(1.0f, std::numeric_limits<float>::quiet_NaN());
  cam.zoom(std::numeric_limits<float>::max());
  cam.zoom(std::numeric_limits<float>::min());

  EXPECT_EQ(cam.scale(), engine::vec2(2.0f, 3.0f));
  EXPECT_EQ(cam.screen_bounds(), original);
  EXPECT_EQ(cam.screen_coordinates({401.0f, 301.0f}), engine::vec2(402.0f, 303.0f));
}
