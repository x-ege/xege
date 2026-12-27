add_executable(ege_visual_scenes visual_scenes.cpp)
set_target_properties(ege_visual_scenes PROPERTIES
    CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_include_directories(ege_visual_scenes PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../common")
target_link_libraries(ege_visual_scenes PRIVATE xege)
if(WIN32)
    target_compile_definitions(ege_visual_scenes PRIVATE SHOW_CONSOLE=1 EGE_GRAPH_NO_LIB NOMINMAX=1)
endif()

foreach(scene IN ITEMS alpha clip rotate path text)
    set(output_dir "${CMAKE_BINARY_DIR}/test-artifacts/$<CONFIG>/visual.${scene}")
    file(GENERATE OUTPUT "${output_dir}/.keep" CONTENT "test-artifacts/$<CONFIG>/visual.${scene}\n")
    add_test(NAME visual.${scene} COMMAND ege_visual_scenes ${scene})
    set_tests_properties(visual.${scene} PROPERTIES
        WORKING_DIRECTORY "${output_dir}" LABELS "visual;${scene};headless" TIMEOUT 15)
endforeach()
