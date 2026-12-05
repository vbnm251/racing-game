add_library(utils STATIC)

target_sources(utils
        PUBLIC
        "camera.h"
        "assets_manager.h"
        "grid.h"
        PRIVATE
        "camera.cpp"
        "assets_manager.cpp"
)

target_link_libraries(utils
        PUBLIC core quill
        PRIVATE stb_image EnTT)