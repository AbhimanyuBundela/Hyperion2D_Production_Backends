add_library(HyperionImGui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp)
target_include_directories(HyperionImGui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(HyperionImGui PUBLIC SDL3::SDL3)
add_executable(Hyperion2DEditor main.cpp ProjectData.cpp TextureLoader.cpp SceneRuntime.cpp SceneCamera.cpp)
target_link_libraries(Hyperion2DEditor PRIVATE HyperionImGui SDL3::SDL3 box2d)
target_include_directories(Hyperion2DEditor PRIVATE ${PROJECT_SOURCE_DIR} ${stb_SOURCE_DIR})
target_compile_definitions(Hyperion2DEditor PRIVATE SDL_MAIN_HANDLED)
if(WIN32)
  add_custom_command(TARGET Hyperion2DEditor POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:Hyperion2DEditor>)
endif()
if(H2D_BUILD_TESTS)
  add_executable(Hyperion2DEditorProjectTests project_tests.cpp ProjectData.cpp)
  target_include_directories(Hyperion2DEditorProjectTests PRIVATE ${PROJECT_SOURCE_DIR})
  target_compile_options(Hyperion2DEditorProjectTests PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/UNDEBUG>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-UNDEBUG>)
  add_test(NAME Hyperion2DEditorProjectTests COMMAND Hyperion2DEditorProjectTests)
  add_executable(Hyperion2DEditorSceneRuntimeTests scene_runtime_tests.cpp SceneRuntime.cpp ProjectData.cpp)
  target_link_libraries(Hyperion2DEditorSceneRuntimeTests PRIVATE box2d)
  target_include_directories(Hyperion2DEditorSceneRuntimeTests PRIVATE ${PROJECT_SOURCE_DIR})
  target_compile_options(Hyperion2DEditorSceneRuntimeTests PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/UNDEBUG>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-UNDEBUG>)
  add_test(NAME Hyperion2DEditorSceneRuntimeTests COMMAND Hyperion2DEditorSceneRuntimeTests)
  add_executable(Hyperion2DEditorSceneCameraTests scene_camera_tests.cpp SceneCamera.cpp)
  target_include_directories(Hyperion2DEditorSceneCameraTests PRIVATE ${PROJECT_SOURCE_DIR})
  target_compile_options(Hyperion2DEditorSceneCameraTests PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/UNDEBUG>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-UNDEBUG>)
  add_test(NAME Hyperion2DEditorSceneCameraTests COMMAND Hyperion2DEditorSceneCameraTests)
endif()

add_executable(Hyperion2DPreview PreviewMain.cpp ProjectData.cpp TextureLoader.cpp)
target_link_libraries(Hyperion2DPreview PRIVATE SDL3::SDL3 box2d)
target_include_directories(Hyperion2DPreview PRIVATE ${PROJECT_SOURCE_DIR} ${stb_SOURCE_DIR})
target_compile_definitions(Hyperion2DPreview PRIVATE SDL_MAIN_HANDLED)
if(WIN32)
  add_custom_command(TARGET Hyperion2DPreview POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:Hyperion2DPreview>)
endif()
