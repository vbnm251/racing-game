add_library(render STATIC)

target_sources(render
        PUBLIC
        "render_system.h"
        "camera.h"
        "sdl_handles.h"
        "texture_system.h"
        "render_types.h"
        PRIVATE
        "texture_system.cpp"
        "render_system.cpp"
        "camera.cpp"
        "sdl_handles.cpp"
)

target_link_libraries(render PUBLIC basic-types SDL3-shared quill)