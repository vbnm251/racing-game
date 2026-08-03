add_library(game-engine STATIC)

target_sources(game-engine
        PUBLIC
        "game.h"
        "assets_manager.h"
        "car_types.h"
        PRIVATE
        "game.cpp"
        "assets_manager.cpp"
)

target_link_libraries(game-engine
        PUBLIC render physics input_h EnTT quill
        PRIVATE tomlplusplus_tomlplusplus stb_image
)