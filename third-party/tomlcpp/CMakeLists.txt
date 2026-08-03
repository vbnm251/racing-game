include(FetchContent)

message(STATUS "Fetching toml++...")

FetchContent_Declare(
    tomlplusplus
    URL https://github.com/marzer/tomlplusplus/archive/refs/tags/v3.4.0.tar.gz
    SYSTEM
)

FetchContent_MakeAvailable(tomlplusplus)

target_compile_definitions(tomlplusplus_tomlplusplus INTERFACE TOML_EXCEPTIONS=0)