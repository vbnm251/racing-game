add_library(track_data STATIC track.h track.cpp track_config.h track_config.cpp)
target_link_libraries(track_data PUBLIC core PRIVATE nlohmann_json::nlohmann_json quill)

add_library(racing_engine STATIC)

target_sources(racing_engine
        PUBLIC
        "engine.h"
        "car_config.h"
        "units.h"
        PRIVATE
        "engine.cpp"
        "car_config.cpp"
)

target_link_libraries(racing_engine
        PUBLIC core render physics input_h utils EnTT quill track_data
        PRIVATE tomlplusplus_tomlplusplus
)
