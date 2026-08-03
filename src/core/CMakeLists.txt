add_library(physics STATIC)

target_sources(physics
        PUBLIC
        "physic_object.h"
        "physics_system.h"
        "helpers.h"
        PRIVATE
        "physic_object.cpp"
        "physics_system.cpp"
)

target_link_libraries(physics PUBLIC eigen basic-types)