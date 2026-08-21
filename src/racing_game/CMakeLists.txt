add_library(game-engine STATIC)

target_sources(game-engine
        PUBLIC
        "game.h"
        PRIVATE
        "car_config.h"
        "track.h"
        "game.cpp"
        "car_config.cpp"
        "track.cpp"
)

target_link_libraries(game-engine
        PUBLIC racing_engine
        PRIVATE nlohmann_json::nlohmann_json tomlplusplus_tomlplusplus
)