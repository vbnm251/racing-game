#include <gtest/gtest.h>

#include <cmath>
#include <fstream>
#include <iterator>
#include <numbers>
#include <string>

#include "physics/helpers.h"
#include "physics/physics_system.h"
#include "racing_engine/car_config.h"
#include "racing_engine/units.h"

namespace {

constexpr float HALF_PI = std::numbers::pi_v<float> * 0.5f;

TEST(Physics, FreeRotationPreservesWorldVelocity) {
  physics::physic_object body{.weight = 2.0f, .angular_speed = HALF_PI, .forward_speed = 10.0f};
  engine::position pos{0.0f, 0.0f, 0.0f};
  for (int i = 0; i < 60; ++i) {
    physics::update_position(body, pos, 1.0f / 60.0f);
  }
  EXPECT_NEAR(pos.x(), 10.0f, 1e-4f);
  EXPECT_NEAR(pos.y(), 0.0f, 1e-4f);
  EXPECT_NEAR(pos.z(), HALF_PI, 1e-5f);
  EXPECT_NEAR(body.forward_speed, 0.0f, 1e-4f);
  EXPECT_NEAR(body.normal_speed, -10.0f, 1e-4f);
}

TEST(Physics, OffCenterImpulseUsesWorldCoordinates) {
  physics::physic_object body{.weight = 2.0f};
  engine::position pos{3.0f, 5.0f, -HALF_PI};
  physics::apply_impulse_at_point(body, {4.0f, -6.0f}, {3.0f, 3.0f}, pos, 4.0f);
  EXPECT_NEAR(body.forward_speed, 3.0f, 1e-6f);
  EXPECT_NEAR(body.normal_speed, 2.0f, 1e-6f);
  EXPECT_FLOAT_EQ(body.angular_speed, 2.0f);
  physics::update_position(body, pos, 0.5f);
  EXPECT_NEAR(pos.x(), 4.0f, 1e-6f);
  EXPECT_NEAR(pos.y(), 3.5f, 1e-6f);
  EXPECT_NEAR(pos.z(), -HALF_PI + 1.0f, 1e-6f);
}

TEST(Physics, AngularDampingIsExponentialAndPreservesSmallInputs) {
  physics::physic_object body{.weight = 2.0f};
  physics::apply_torque(body, -0.08f, 4.0f, 0.5f);
  const physics::physics_object_resistance_params resistance{.angular_damp = 2.5f};
  for (int i = 0; i < 60; ++i) {
    physics::resistance(body, resistance, 1.0f / 60.0f);
  }
  EXPECT_NEAR(body.angular_speed, -0.01f * std::exp(-2.5f), 1e-8f);
}

TEST(Physics, AxlesDissipateEnergyNearRest) {
  const engine::rectangle size{.w = 2.0f, .h = 4.5f};
  physics::physic_object body{.weight = 1200.0f, .angular_speed = 0.02f, .normal_speed = 0.01f};
  const float inertia = math::moment_of_inertia(size, body.weight);
  const auto energy = [&] {
    return 0.5f * (body.weight * (body.forward_speed * body.forward_speed +
                                  body.normal_speed * body.normal_speed) +
                   inertia * body.angular_speed * body.angular_speed);
  };
  for (int i = 0; i < 20; ++i) {
    const float before = energy();
    physics::vehicle::turn(body, size, 0.0f, {.front_grip = 1.0f, .rear_grip = 1.0f}, 100000.0f,
                           1.0f / 60.0f);
    EXPECT_LE(energy(), before);
  }
  EXPECT_LT(energy(), 1e-8f);
}

struct vehicle : testing::Test {
  struct state {
    physics::physic_object body;
    engine::position pos;
  };

  config::car_config car{};

  void SetUp() override {
    std::ifstream input(RACING_ASSETS_DIR "car.toml");
    ASSERT_TRUE(input);
    const std::string text{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    const auto parsed = config::car_config::load(text);
    ASSERT_TRUE(parsed) << parsed.error();
    car = *parsed;
  }

  // hold the controls for one second, then release them
  state drive(float speed, physics::vehicle::vehicle_control control, int hz = 60,
              int coast_steps = 0) const {
    auto world = physics::physics_system::create();
    const auto& params = car.physics.vehicle_params;
    const auto key = world.create_dynamic_physic_object(
        {0.0f, 0.0f, 0.0f}, car.physics.car_size,
        {.weight = car.physics.car_weight, .forward_speed = speed}, params.damping_params);
    auto& body = world.get_physic_object(key);
    const float dt = 1.0f / static_cast<float>(hz);
    for (int i = 0; i < hz + coast_steps; ++i) {
      if (i == hz) {
        control = {};
      }
      physics::vehicle::apply_control(body, world.get_rectangle(key), control, params.force_params,
                                      dt);
      world.step(dt);
    }
    return {.body = body, .pos = world.get_position(key)};
  }
};

TEST_F(vehicle, StartAngleAndTextureOffsetAreRadians) {
  EXPECT_FLOAT_EQ(car.default_texture_rotation, -HALF_PI);
  EXPECT_FLOAT_EQ(engine::radians_to_degrees(-HALF_PI + car.default_texture_rotation), -180.0f);
}

TEST_F(vehicle, SteeringAtRestCannotMoveOrSpinTheCar) {
  for (int hz : {30, 60, 120}) {
    for (bool drift : {false, true}) {
      const auto [body, pos] = drive(0.0f, {.steering = 1.0f, .drift_active = drift}, hz);
      EXPECT_EQ(pos, engine::position::Zero());
      EXPECT_EQ(body.forward_speed, 0.0f);
      EXPECT_EQ(body.normal_speed, 0.0f);
      EXPECT_EQ(body.angular_speed, 0.0f);
    }
  }
}

TEST_F(vehicle, PullsAwayFromRestWithOrWithoutSteering) {
  const auto straight = drive(0.0f, {.acceleration = 1.0f});
  const auto& params = car.physics.vehicle_params;
  const float acceleration = params.force_params.acceleration_force / car.physics.car_weight -
                             params.damping_params.forward_damp;
  constexpr float duration = 1.0f;
  EXPECT_NEAR(straight.body.forward_speed, acceleration * duration, 1e-4f);
  EXPECT_EQ(straight.pos.y(), 0.0f);
  EXPECT_EQ(straight.pos.z(), 0.0f);

  const auto right = drive(0.0f, {.acceleration = 1.0f, .steering = 1.0f});
  EXPECT_GT(right.body.forward_speed, 0.0f);
  EXPECT_GT(right.pos.x(), 0.0f);
  EXPECT_GT(right.pos.y(), 0.0f);
  EXPECT_GT(right.pos.z(), 0.0f);
}

TEST_F(vehicle, TurnsAreMirroredAndResponsive) {
  const auto right = drive(10.0f, {.steering = 1.0f});
  const auto left = drive(10.0f, {.steering = -1.0f});
  EXPECT_GT(right.pos.z(), 0.4f);
  EXPECT_LT(right.pos.z(), 0.8f);
  EXPECT_GT(right.pos.y(), 0.0f);
  EXPECT_NEAR(right.pos.x(), left.pos.x(), 1e-5f);
  EXPECT_NEAR(right.pos.y(), -left.pos.y(), 1e-5f);
  EXPECT_NEAR(right.pos.z(), -left.pos.z(), 1e-5f);
  EXPECT_GT(drive(10.0f, {.steering = 0.05f}).pos.z(), 0.0f);
}

TEST_F(vehicle, BrakingStopsWithoutReversing) {
  const auto [body, pos] = drive(10.0f, {.brake = 1.0f});
  EXPECT_GT(pos.x(), 0.0f);
  EXPECT_EQ(body.forward_speed, 0.0f);
  EXPECT_EQ(pos.y(), 0.0f);
  EXPECT_EQ(pos.z(), 0.0f);
}

TEST_F(vehicle, DriftIncreasesSideslipAndReleasesCleanly) {
  const auto regular = drive(20.0f, {.steering = 1.0f});
  const physics::vehicle::vehicle_control drift{.steering = 1.0f, .drift_active = true};
  const auto sliding = drive(20.0f, drift);
  EXPECT_GT(sliding.pos.z(), regular.pos.z());
  EXPECT_GT(std::abs(sliding.body.normal_speed), std::abs(regular.body.normal_speed) + 2.0f);
  const auto recovered = drive(20.0f, drift, 60, 90);
  EXPECT_GT(recovered.body.forward_speed, 0.0f);
  EXPECT_LT(recovered.pos.z(), HALF_PI);
  EXPECT_NEAR(recovered.body.normal_speed, 0.0f, 0.2f);
  EXPECT_NEAR(recovered.body.angular_speed, 0.0f, 0.05f);
}

TEST_F(vehicle, TurnConvergesAsTheStepShrinks) {
  const auto turn = [this](int hz) { return drive(20.0f, {.steering = 1.0f}, hz).pos; };
  const auto coarse = turn(30);
  const auto normal = turn(60);
  const auto fine = turn(120);
  EXPECT_LT((fine - normal).head<2>().norm(), (normal - coarse).head<2>().norm());
  EXPECT_LT(std::abs(fine.z() - normal.z()), std::abs(normal.z() - coarse.z()));
  EXPECT_LT((fine - normal).head<2>().norm(), 0.1f);
  EXPECT_NEAR(fine.z(), normal.z(), 0.01f);
}

}  // namespace
