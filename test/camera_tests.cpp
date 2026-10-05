#include <gtest/gtest.h>

#include <cmath>
#include <numbers>

#include "utils/camera.h"

TEST(Camera, Construction) {
  engine::camera cam(800.0f, 600.0f);

  EXPECT_FLOAT_EQ(cam.screen_sizes().w, 800.0f);
  EXPECT_FLOAT_EQ(cam.screen_sizes().h, 600.0f);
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
}

TEST(Camera, RotateAccumulates) {
  engine::camera cam(800.0f, 600.0f);
  float a1 = std::numbers::pi_v<float> / 6.0f;
  float a2 = std::numbers::pi_v<float> / 3.0f;

  cam.rotate(a1);
  cam.rotate(a2);

  EXPECT_FLOAT_EQ(cam.rotation(), a1 + a2);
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

  EXPECT_FLOAT_EQ(screen.x(), 50.0f);
  EXPECT_FLOAT_EQ(screen.y(), 30.0f);
}

TEST(Camera, ZoomTransform) {
  engine::camera cam(800.0f, 600.0f);
  cam.zoom(2.0f);

  engine::vec2 screen = cam.screen_coordinates({10.0f, 20.0f});

  EXPECT_FLOAT_EQ(screen.x(), 20.0f);
  EXPECT_FLOAT_EQ(screen.y(), 40.0f);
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

  engine::vec2 screen = cam.screen_coordinates({1.0f, 0.0f});

  EXPECT_NEAR(screen.x(), 0.0f, 1e-5f);
  EXPECT_NEAR(screen.y(), 1.0f, 1e-5f);
}
