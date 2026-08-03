include(FetchContent)

message(STATUS "Fetching entt...")
FetchContent_Declare(
        entt
        URL https://github.com/skypjack/entt/archive/refs/tags/v3.16.0.tar.gz
        SYSTEM)

FetchContent_MakeAvailable(entt)