include(FetchContent)

set(SDL_SHARED ON)
message(STATUS "Fetching sdl3 (shared)...")

FetchContent_Declare(
        sdl3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG        release-3.4.12
        SYSTEM
        OVERRIDE_FIND_PACKAGE
)

FetchContent_MakeAvailable(sdl3)