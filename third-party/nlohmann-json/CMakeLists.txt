include(FetchContent)

message(STATUS "Fetching nlohmann_json...")

FetchContent_Declare(
    nlohmann_json_fetch
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    SYSTEM
)

set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")

FetchContent_GetProperties(nlohmann_json_fetch)
if(NOT nlohmann_json_fetch_POPULATED)
    FetchContent_MakeAvailable(nlohmann_json_fetch)
endif()
