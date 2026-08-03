include(FetchContent)

message(STATUS "Fetching stb_image...")

FetchContent_Declare(
    stb_image_fetch
    GIT_REPOSITORY https://github.com/nothings/stb.git
    SYSTEM
)

FetchContent_GetProperties(stb_image_fetch)
if(NOT stb_image_fetch_POPULATED)
    FetchContent_MakeAvailable(stb_image_fetch)
endif()

add_library(stb_image INTERFACE)
target_include_directories(stb_image INTERFACE ${stb_image_fetch_SOURCE_DIR})
