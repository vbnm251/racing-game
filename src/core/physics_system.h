#ifndef PHYSICS_SYSTEM_H
#define PHYSICS_SYSTEM_H

#include <vector>

#include "physic_object.h"
#include "vehicle.h"

namespace core {
using PhysicObjectKey = std::uint32_t;

struct physics_system {
 private:
  static constexpr float COLLISION_ENERGY_LOSS = 0.4f;

  // TODO: divide storage for dynamic and static objects
  std::vector<physic_object> objects;
  std::vector<engine::position> positions;
  std::vector<engine::rectangle> sizes;
  std::vector<vehicle::vehicle_params> vehicle_params;

  void collide_all_objects();

 public:
  static physics_system create();

  PhysicObjectKey create_vehicle(std::size_t idx, engine::position pos, engine::rectangle size,
                                 physic_object obj, vehicle::vehicle_params params);

  const physic_object& get_physic_object(PhysicObjectKey key) const;

  const engine::position& get_position(PhysicObjectKey key) const;

  const engine::rectangle& get_rectangle(PhysicObjectKey key) const;

  // todo: need to pass force parameters here
  void update_objects(const std::vector<vehicle::vehicle_control>& controls, float dt);
};
}  // namespace core
#endif  // PHYSICS_SYSTEM_H