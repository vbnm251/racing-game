add_library(game-engine STATIC)

target_sources(game-engine
        PUBLIC
        "game.h"
        "assets_manager.h"
        PRIVATE
        "car_config.h"
        "track_config.h"
        "game.cpp"
        "assets_manager.cpp"
        "car_config.cpp"
        "track_config.cpp"
)

target_link_libraries(game-engine
        PUBLIC quill render physics input_h EnTT
        PRIVATE stb_image nlohmann_json::nlohmann_json tomlplusplus_tomlplusplus
)