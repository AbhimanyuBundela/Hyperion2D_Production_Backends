add_executable(Hyperion2DGame main.cpp CharacterMotor2D.cpp)
target_link_libraries(Hyperion2DGame PRIVATE Hyperion2D)
target_include_directories(Hyperion2DGame PRIVATE ${PROJECT_SOURCE_DIR})
if(WIN32)
 add_custom_command(TARGET Hyperion2DGame POST_BUILD
   COMMAND ${CMAKE_COMMAND} -E copy_if_different
           $<TARGET_FILE:SDL3::SDL3>
           $<TARGET_FILE_DIR:Hyperion2DGame>
   COMMENT "Deploying SDL3 runtime next to Hyperion2DGame")
endif()
