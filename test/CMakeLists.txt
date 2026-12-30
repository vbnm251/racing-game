add_executable(game-tests)

target_sources(game-tests PRIVATE grid_tests.cpp camera_tests.cpp track_tests.cpp physics_tests.cpp)

target_link_libraries(game-tests PRIVATE utils track_data car_data physics GTest::gtest_main)
target_compile_definitions(game-tests PRIVATE RACING_ASSETS_DIR="${PROJECT_SOURCE_DIR}/assets/")

if(MSVC)
    target_compile_options(game-tests PRIVATE /EHsc)
    target_compile_definitions(game-tests PRIVATE _HAS_EXCEPTIONS=1)
else()
    target_compile_options(game-tests PRIVATE -fexceptions)
endif()

include(GoogleTest)
gtest_discover_tests(game-tests)
