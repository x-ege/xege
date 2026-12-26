add_executable(ege_integration_music music_test.cpp)
target_include_directories(ege_integration_music PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../common")
target_link_libraries(ege_integration_music PRIVATE xege)
set_target_properties(ege_integration_music PROPERTIES
    CXX_STANDARD 11 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)

if(WIN32)
    # MCI_OPEN may contact a device even for a missing file.
    target_compile_definitions(ege_integration_music PRIVATE SHOW_CONSOLE=1 EGE_GRAPH_NO_LIB NOMINMAX=1)
    return()
endif()

set(music_dir "${CMAKE_CURRENT_BINARY_DIR}/run/$<CONFIG>")
set_target_properties(ege_integration_music PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${music_dir}")
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # Keep a missing backend symbol local to this CTest result.
    set_target_properties(ege_integration_music PROPERTIES EXCLUDE_FROM_ALL YES)
    add_test(NAME integration.music
        COMMAND "${CMAKE_CTEST_COMMAND}" --build-and-test "${CMAKE_SOURCE_DIR}" "${CMAKE_BINARY_DIR}"
            --build-generator "${CMAKE_GENERATOR}" --build-nocmake --build-noclean
            --build-target ege_integration_music -C "$<CONFIG>"
            --build-run-dir "${music_dir}" --test-command "$<TARGET_FILE:ege_integration_music>")
    set_tests_properties(integration.music PROPERTIES RUN_SERIAL TRUE TIMEOUT 90)
else()
    add_test(NAME integration.music COMMAND ege_integration_music)
    set_tests_properties(integration.music PROPERTIES WORKING_DIRECTORY "${music_dir}" TIMEOUT 15)
endif()
set_tests_properties(integration.music PROPERTIES LABELS "integration;headless;music")
