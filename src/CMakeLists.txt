add_library(basic-types INTERFACE basic_types.h logging_system.h)
target_link_libraries(basic-types INTERFACE eigen)
target_include_directories(basic-types INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(physics)
add_subdirectory(render)
add_subdirectory(input)
add_subdirectory(core)
add_subdirectory(racing_game)
