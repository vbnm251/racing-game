add_library(input_h STATIC)

target_sources(input_h
        PUBLIC
        "input_system.h"
        "keycodes.h"
        PRIVATE
        "input_system.cpp"
)

target_link_libraries(input_h
        PUBLIC basic-types quill
        PRIVATE SDL3-shared)