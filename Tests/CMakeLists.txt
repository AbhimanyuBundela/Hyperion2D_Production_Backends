add_executable(Hyperion2DTests tests.cpp ../Game/CharacterMotor2D.cpp)
target_link_libraries(Hyperion2DTests PRIVATE Hyperion2D)
target_include_directories(Hyperion2DTests PRIVATE ${PROJECT_SOURCE_DIR})
target_compile_options(Hyperion2DTests PRIVATE
  $<$<CXX_COMPILER_ID:MSVC>:/UNDEBUG>
  $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-UNDEBUG>)
add_test(NAME Hyperion2DTests COMMAND Hyperion2DTests)
if(WIN32)
 add_custom_command(TARGET Hyperion2DTests POST_BUILD
   COMMAND ${CMAKE_COMMAND} -E copy_if_different
           $<TARGET_FILE:SDL3::SDL3>
           $<TARGET_FILE_DIR:Hyperion2DTests>)
endif()
