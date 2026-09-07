include(FetchContent)

message(STATUS "Fetching gtest...")

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
    SYSTEM
)

set(gtest_force_shared_crt ON CACHE INTERNAL "")

FetchContent_GetProperties(googletest)
if(NOT googletest_POPULATED)
    FetchContent_MakeAvailable(googletest)
endif()

if(MSVC)
    foreach(target gtest gtest_main)
        get_target_property(opts ${target} COMPILE_OPTIONS)
        if(opts)
            list(REMOVE_ITEM opts "/EHs-c-")
            set_target_properties(${target} PROPERTIES COMPILE_OPTIONS "${opts}")
        endif()
        target_compile_options(${target} PRIVATE /EHsc)
        target_compile_definitions(${target} PRIVATE _HAS_EXCEPTIONS=1)
    endforeach()
endif()
