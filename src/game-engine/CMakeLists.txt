add_library(game-engine STATIC)

target_sources(game-engine
        PUBLIC
        "game.h"
        "assets_manager.h"
        PRIVATE
        "car_config.h"
        "game.cpp"
        "assets_manager.cpp"
        "car_config.cpp"
)

target_link_libraries(game-engine
        PUBLIC quill render physics input_h EnTT tomlplusplus_tomlplusplus
        PRIVATE stb_image
)