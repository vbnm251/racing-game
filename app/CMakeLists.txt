add_executable(racing-app)
target_sources(racing-app PRIVATE racing.cpp)


target_link_libraries(racing-app PRIVATE game-engine quill)

if(WIN32)
    add_custom_command(TARGET racing-app POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:racing-app>
            $<TARGET_FILE_DIR:racing-app>
            COMMAND_EXPAND_LISTS
            COMMENT "Copying required DLLs to the executable directory"
    )
elseif(UNIX)
    set_target_properties(racing-app PROPERTIES
            INSTALL_RPATH_USE_LINK_PATH TRUE
            BUILD_WITH_INSTALL_RPATH FALSE
    )
endif()

add_custom_command(TARGET racing-app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E remove_directory
        "$<TARGET_FILE_DIR:racing-app>/assets"
        COMMAND ${CMAKE_COMMAND} -E create_symlink
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:racing-app>/assets"
        COMMENT "Symlinking assets folder to source"
)