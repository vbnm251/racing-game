add_library(racing_engine STATIC)

target_sources(racing_engine
        PUBLIC
        "engine.h"
        "car_config.h"
        "track_config.h"
        "track.h"
        PRIVATE
        "engine.cpp"
        "car_config.cpp"
        "track.cpp"
        "track_config.cpp"
)

target_link_libraries(racing_engine
        PUBLIC basic-types render physics input_h core EnTT quill
        PRIVATE nlohmann_json::nlohmann_json tomlplusplus_tomlplusplus
)