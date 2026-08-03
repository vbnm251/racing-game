include(FetchContent)

message(STATUS "Fetching eigen...")
FetchContent_Declare(
        eigen
        URL https://gitlab.com/libeigen/eigen/-/archive/master/eigen-master.tar.gz?ref_type=heads
        SYSTEM
)

FetchContent_MakeAvailable(eigen)