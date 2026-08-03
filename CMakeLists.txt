cmake_minimum_required(VERSION 3.28)
project(racing)

set(CMAKE_CXX_STANDARD 23)

add_custom_target(check-format
    COMMAND ${CMAKE_SOURCE_DIR}/scripts/check-format.sh
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Checking code formatting with clang-format"
)

set(LOG_LEVEL "TRACE")

add_subdirectory(third-party)

add_subdirectory(src)
add_subdirectory(app)
add_subdirectory(test)