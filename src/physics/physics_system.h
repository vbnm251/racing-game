#ifndef PHYSICS_SYSTEM_H
#define PHYSICS_SYSTEM_H

#include <span>
#include <vector>

#include "physic_object.h"

namespace physics {

using physic_object_key = std::uint32_t;

struct physics_system {
 private:
  static constexpr float COLLISION_ENERGY_LOSS = 0.4f;

  // TODO: divide storage for dynamic and static objects

  struct dynamic_objects {
    std::vector<engine::position> positions;
    std::vector<engine::rectangle> sizes;
    std::vector<physic_object> objects;
    std::vector<physics_object_resistance_params> resistance_params;
  } dynamic_objects_;

  void collide_all_objects();

 public:
  static physics_system create();

  physic_object_key create_dynamic_physic_object(engine::position pos, engine::rectangle size,
                                                 physic_object obj,
                                                 physics_object_resistance_params params);

  // TODO: somehow divide getters for static and dynamic objects

  physic_object& get_physic_object(physic_object_key key);
  const physic_object& get_physic_object(physic_object_key key) const;

  engine::position& get_position(physic_object_key key);
  const engine::position& get_position(physic_object_key key) const;

  engine::rectangle& get_rectangle(physic_object_key key);
  const engine::rectangle& get_rectangle(physic_object_key key) const;

  // gets all physics_object parameters for all dynamic objects of the physics world
  std::span<engine::position> get_positions();
  std::span<engine::rectangle> get_rectangles();
  std::span<physic_object> get_objects();
  std::span<physics_object_resistance_params> get_resistances();

  void step(float dt);
};
}  // namespace physics
#endif  // PHYSICS_SYSTEM_H