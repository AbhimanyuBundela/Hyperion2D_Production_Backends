add_executable(Hyperion2DTests tests.cpp)
target_link_libraries(Hyperion2DTests PRIVATE Hyperion2D)
target_include_directories(Hyperion2DTests PRIVATE ${PROJECT_SOURCE_DIR})
add_test(NAME Hyperion2DTests COMMAND Hyperion2DTests)
if(WIN32)
 add_custom_command(TARGET Hyperion2DTests POST_BUILD
   COMMAND ${CMAKE_COMMAND} -E copy_if_different
           $<TARGET_FILE:SDL3::SDL3>
           $<TARGET_FILE_DIR:Hyperion2DTests>
   COMMENT "Deploying SDL3 runtime next to Hyperion2DTests")
endif()
