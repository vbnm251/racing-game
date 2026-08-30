add_library(core STATIC)

target_sources(core
        PUBLIC
        "camera.h"
        "assets_manager.h"
        "grid.h"
        PRIVATE
        "camera.cpp"
        "assets_manager.cpp"
)

target_link_libraries(core
        PUBLIC basic-types quill
        PRIVATE stb_image EnTT)