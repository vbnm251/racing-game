add_library(racing_engine STATIC)

target_sources(racing_engine
        PUBLIC "engine.h"
        PRIVATE "engine.cpp"
)

target_link_libraries(racing_engine
        PUBLIC basic-types render physics input_h core EnTT quill
)