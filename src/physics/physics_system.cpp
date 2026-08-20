#include "physics_system.h"

#include <cassert>

namespace physics {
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

physic_object_key physics_system::create_vehicle(std::size_t idx, engine::position pos,
                                               engine::rectangle size, physic_object obj,
                                               vehicle::vehicle_params params) {
  assert(objects.size() == positions.size() &&
         "object, positions and idx must be the "
         "same size");

  objects.push_back(std::move(obj));
  positions.push_back(std::move(pos));
  sizes.push_back(std::move(size));
  vehicle_params.push_back(std::move(params));

  return objects.size() - 1;
}

const physic_object& physics_system::get_physic_object(physic_object_key key) const {
  assert(key < objects.size() && "PhysicObjectKey out of range");
  return objects[key];
}

const engine::position& physics_system::get_position(physic_object_key key) const {
  assert(key < objects.size() && "PhysicObjectKey out of range");
  return positions[key];
}

const engine::rectangle& physics_system::get_rectangle(physic_object_key key) const {
  assert(key < objects.size() && "PhysicObjectKey out of range");
  return sizes[key];
}

void physics_system::update_objects(const std::vector<vehicle::vehicle_control>& controls,
                                    float dt) {
  // collide_all_objects();

  assert(controls.size() == objects.size());
  for (std::size_t i = 0; i < controls.size(); ++i) {
    const auto& params = vehicle_params[i];

    resistance(objects[i], params.damping_params, dt);

    vehicle::accelerate(objects[i],
                        params.force_params.acceleration_force * controls[i].acceleration, dt);
    vehicle::brake(objects[i], params.force_params.brake_force * controls[i].brake, dt);

    float rear_grip = params.force_params.grip;
    if (controls[i].drift_active) {
      rear_grip *= params.drift_grip_factor;
    }

    vehicle::turn(objects[i], sizes[i], controls[i].steering * params.force_params.max_wheel_angle,
                  {params.force_params.grip, rear_grip}, params.force_params.cornering_stiffness,
                  dt);

    update_position(objects[i], positions[i], dt);
  }
}
}  // namespace physics