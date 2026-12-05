add_library(game-engine STATIC)

target_sources(game-engine
        PUBLIC
        "game.h"
        PRIVATE
        "game.cpp"
)

target_link_libraries(game-engine
        PUBLIC racing_engine
)