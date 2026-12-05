add_executable(core-tests)

target_sources(core-tests PRIVATE grid_tests.cpp camera_tests.cpp)

target_link_libraries(core-tests PRIVATE utils GTest::gtest_main)

if(MSVC)
    target_compile_options(core-tests PRIVATE /EHsc)
    target_compile_definitions(core-tests PRIVATE _HAS_EXCEPTIONS=1)
else()
    target_compile_options(core-tests PRIVATE -fexceptions)
endif()

include(GoogleTest)
gtest_discover_tests(core-tests)