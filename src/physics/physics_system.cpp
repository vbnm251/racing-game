#include "physics_system.h"

#include <cassert>

namespace physics {
physics_system physics_system::create() { return physics_system{}; }

void physics_system::collide_all_objects() {
  // todo: divide to static and dynamic or use
}

physic_object_key physics_system::create_dynamic_physic_object(
    engine::position pos, engine::rectangle size, physic_object obj,
    physics_object_resistance_params params) {
  dynamic_objects_.objects.push_back(std::move(obj));
  dynamic_objects_.positions.push_back(std::move(pos));
  dynamic_objects_.sizes.push_back(std::move(size));
  dynamic_objects_.resistance_params.push_back(std::move(params));

  return dynamic_objects_.objects.size() - 1;
}

physic_object& physics_system::get_physic_object(physic_object_key key) {
  return dynamic_objects_.objects[key];
}

const physic_object& physics_system::get_physic_object(physic_object_key key) const {
  return dynamic_objects_.objects[key];
}
engine::position& physics_system::get_position(physic_object_key key) {
  return dynamic_objects_.positions[key];
}

const engine::position& physics_system::get_position(physic_object_key key) const {
  return dynamic_objects_.positions[key];
}

engine::rectangle& physics_system::get_rectangle(physic_object_key key) {
  return dynamic_objects_.sizes[key];
}

const engine::rectangle& physics_system::get_rectangle(physic_object_key key) const {
  return dynamic_objects_.sizes[key];
}

std::span<engine::position> physics_system::get_positions() { return {dynamic_objects_.positions}; }
std::span<engine::rectangle> physics_system::get_rectangles() { return {dynamic_objects_.sizes}; }
std::span<physic_object> physics_system::get_objects() { return {dynamic_objects_.objects}; }
std::span<physics_object_resistance_params> physics_system::get_resistances() {
  return {dynamic_objects_.resistance_params};
}

void physics_system::step(float dt) {
  // TODO: collide everything
  for (std::size_t i = 0; i < dynamic_objects_.objects.size(); ++i) {
    resistance(dynamic_objects_.objects[i], dynamic_objects_.resistance_params[i], dt);
    update_position(dynamic_objects_.objects[i], dynamic_objects_.positions[i], dt);
  }
}
}  // namespace physics