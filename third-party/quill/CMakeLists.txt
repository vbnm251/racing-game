include(FetchContent)

message(STATUS "Fetching quill logger library")
FetchContent_Declare(
        quill
        URL https://github.com/odygrd/quill/archive/refs/tags/v12.0.0.tar.gz
        SYSTEM)

FetchContent_MakeAvailable(quill)

if (LOG_LEVEL STREQUAL "TRACE")
    set(QUILL_ACTIVE_LEVEL "QUILL_COMPILE_ACTIVE_LOG_LEVEL_TRACE_L3")
elseif (LOG_LEVEL STREQUAL "DEBUG")
    set(QUILL_ACTIVE_LEVEL "QUILL_COMPILE_ACTIVE_LOG_LEVEL_DEBUG")
elseif (LOG_LEVEL STREQUAL "INFO")
    set(QUILL_ACTIVE_LEVEL "QUILL_COMPILE_ACTIVE_LOG_LEVEL_INFO")
elseif (LOG_LEVEL STREQUAL "WARNING")
    set(QUILL_ACTIVE_LEVEL "QUILL_COMPILE_ACTIVE_LOG_LEVEL_WARNING")
elseif (LOG_LEVEL STREQUAL "ERROR")
    set(QUILL_ACTIVE_LEVEL "QUILL_COMPILE_ACTIVE_LOG_LEVEL_ERROR")
else ()
    message(FATAL_ERROR "Invalid LOG_LEVEL specified: ${LOG_LEVEL}")
endif ()

target_compile_definitions(quill INTERFACE QUILL_NO_EXCEPTIONS)
target_compile_definitions(quill INTERFACE QUILL_COMPILE_ACTIVE_LOG_LEVEL=${QUILL_ACTIVE_LEVEL})