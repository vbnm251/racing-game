#include "physics_system.h"

#include <cassert>

namespace core {
physics_system physics_system::create() { return physics_system{}; }

void physics_system::collide_all_objects() {
  // todo: divide to static and dynamic or use
  // some data structure
  for (std::size_t i = 0; i < objects.size(); ++i) {
    for (std::size_t j = i + 1; j < objects.size(); ++j) {
      collide(positions[i], objects[i], positions[j], objects[j], COLLISION_ENERGY_LOSS);
    }
  }
}

PhysicObjectKey physics_system::create_dynamic_object(std::size_t idx, engine::position pos,
                                                      engine::rectangle size, physic_object obj) {
  assert(objects.size() == positions.size() && positions.size() == ecs_indexes.size() &&
         "object, positions and idx must be the "
         "same size");

  objects.push_back(std::move(obj));
  positions.push_back(std::move(pos));
  sizes.push_back(std::move(size));
  ecs_indexes.push_back(idx);

  return objects.size() - 1;
}

const physic_object& physics_system::get_physic_object(PhysicObjectKey key) const {
  assert(key < objects.size() && "PhysicObjectKey out of range");
  return objects[key];
}

const engine::position& physics_system::get_position(PhysicObjectKey key) const {
  assert(key < objects.size() && "PhysicObjectKey out of range");
  return positions[key];
}

const engine::rectangle& physics_system::get_rectangle(PhysicObjectKey key) const {
  assert(key < objects.size() && "PhysicObjectKey out of range");
  return sizes[key];
}

void physics_system::update_physics(float dt) {
  collide_all_objects();
  for (std::size_t i = 0; i < positions.size(); ++i) {
    update_position(objects[i], positions[i], dt);
    resistance(objects[i], dt);
  }
}

// TODO: MOVE!!! [[today]]

static constexpr float ACCELERATION_FORCE = 20000.0f;
static constexpr float BRAKE_FORCE = 100000.0f;
static constexpr float STEERING_ABILITY = 1800.0f;

// todo: need to store force parameters here
void physics_system::update_objects(const std::vector<physic_object_control>& controls, float dt) {
  assert(controls.size() == objects.size());
  for (std::size_t i = 0; i < controls.size(); ++i) {
    accelerate(objects[i], ACCELERATION_FORCE * controls[i].acceleration, dt);
    brake(objects[i], BRAKE_FORCE * controls[i].brake, dt);
    if (controls[i].drift_active) {
      drift(objects[i], STEERING_ABILITY * controls[i].steering, dt);
    } else {
      turn(objects[i], STEERING_ABILITY * controls[i].steering, dt);
    }
  }
}
}  // namespace core