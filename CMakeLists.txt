cmake_minimum_required(VERSION 3.28)
project(racing)

set(CMAKE_CXX_STANDARD 23)

if(MSVC)
    string(REPLACE "/EHsc" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
    add_compile_options(/EHs-c- /arch:AVX)
    add_compile_definitions(_HAS_EXCEPTIONS=0)
else()
    add_compile_options(-fno-exceptions -march=native -mavx)
endif()

set(LOG_LEVEL "TRACE")

add_subdirectory(third-party)
add_subdirectory(src)
add_subdirectory(app)
add_subdirectory(benchmarks)
add_subdirectory(test)