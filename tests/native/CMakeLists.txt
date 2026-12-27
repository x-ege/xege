if(NOT WIN32 AND NOT (APPLE AND EGE_RESOLVED_BACKEND STREQUAL "COREGRAPHICS")
        AND NOT (CMAKE_SYSTEM_NAME STREQUAL "Linux"
            AND EGE_RESOLVED_BACKEND STREQUAL "CAIRO"))
    return()
endif()

set(_ege_native_artifacts "${CMAKE_BINARY_DIR}/test-artifacts/$<CONFIG>")

function(ege_add_native_test target test_name labels)
    add_executable(${target} ${ARGN})
    target_compile_features(${target} PRIVATE cxx_std_17)
    target_compile_definitions(${target} PRIVATE
        EGE_TEST_ARTIFACT_DIR="${_ege_native_artifacts}/${test_name}")
    target_include_directories(${target} PRIVATE
        "${PROJECT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(${target} PRIVATE xege)
    if(WIN32)
        target_compile_definitions(${target} PRIVATE SHOW_CONSOLE=1 EGE_GRAPH_NO_LIB NOMINMAX=1)
        if(MSVC)
            target_compile_options(${target} PRIVATE /utf-8)
        endif()
    endif()
    add_test(NAME ${test_name} COMMAND ${target})
    set_tests_properties(${test_name} PROPERTIES LABELS "native;${labels}")
endfunction()

function(ege_enable_objc_arc target)
    if(CMAKE_GENERATOR STREQUAL "Xcode")
        set_target_properties(${target} PROPERTIES
            XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC YES)
    else()
        target_compile_options(${target} PRIVATE
            "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>")
    endif()
endfunction()

ege_add_native_test(ege_native_public_headers_en native.public_headers_en "headless;headers"
    public_headers_main.cpp
    public_headers_en.cpp)

ege_add_native_test(ege_native_public_headers_zh native.public_headers_zh "headless;headers"
    public_headers_main.cpp
    public_headers_zh.cpp)
target_compile_definitions(ege_native_public_headers_zh PRIVATE EGE_TEST_ZH_HEADER=1)

ege_add_native_test(ege_native_control_focus_contract
    native.ege_control_focus_contract "headless;lifecycle"
    ege_control_focus_contract_test.cpp)
set_tests_properties(native.ege_control_focus_contract PROPERTIES TIMEOUT 15)

# INIT_HIDE still creates an HWND on Windows.
if(NOT WIN32 OR EGE_ENABLE_WINDOW_TESTS)
    add_executable(ege_native_process_exit_contract ege_process_exit_contract.cpp)
    target_compile_features(ege_native_process_exit_contract PRIVATE cxx_std_17)
    target_link_libraries(ege_native_process_exit_contract PRIVATE xege)
    if(WIN32)
        target_compile_definitions(ege_native_process_exit_contract PRIVATE
            SHOW_CONSOLE=1 EGE_GRAPH_NO_LIB NOMINMAX=1)
    endif()

    function(ege_add_exit_test name mode)
        add_test(NAME ${name}
            COMMAND "${CMAKE_COMMAND}"
                "-DEGE_EXIT_PROGRAM=$<TARGET_FILE:ege_native_process_exit_contract>"
                "-DEGE_EXIT_MODE=${mode}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/assert_process_exit.cmake")
        set_tests_properties(${name} PROPERTIES TIMEOUT 15)
        if(WIN32)
            set_tests_properties(${name} PROPERTIES LABELS "native;window;lifecycle" RUN_SERIAL TRUE)
        else()
            set_tests_properties(${name} PROPERTIES LABELS "native;headless;lifecycle")
        endif()
    endfunction()

    ege_add_exit_test(native.ege_process_exit_contract return)
    ege_add_exit_test(native.ege_process_close_contract closegraph)
endif()

if(EGE_ENABLE_WINDOW_TESTS)
    function(ege_add_window_contract name)
        set(target "ege_native_window_${name}_contract")
        set(test_name "native.ege_window_${name}_contract")
        ege_add_native_test(${target} ${test_name} "window;lifecycle"
            "ege_window_${name}_contract.cpp")
        set_tests_properties(${test_name} PROPERTIES RUN_SERIAL TRUE TIMEOUT 15)
        if(APPLE)
            target_sources(${target} PRIVATE public_close_callback_appkit.mm)
            ege_enable_objc_arc(${target})
            set_tests_properties(${test_name} PROPERTIES
                ENVIRONMENT "EGE_HEADLESS=0;EGE_MACOS_TEST_NO_ACTIVATE=1" SKIP_RETURN_CODE 77)
        elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
            target_link_libraries(${target} PRIVATE PkgConfig::EGE_X11)
            set_tests_properties(${test_name} PROPERTIES ENVIRONMENT "EGE_HEADLESS=0")
        endif()
    endfunction()

    ege_add_window_contract(reopen)
    if(NOT WIN32)
        ege_add_window_contract(resize)
    endif()
endif()

# Uses synthetic BGRA buffers only, including when camera capture is disabled.
ege_add_native_test(ege_native_camera_frame_copy native.camera_frame_copy "headless;camera"
    camera_frame_copy_test.cpp)

if(WIN32)
    ege_add_native_test(ege_native_music_contract native.ege_music_contract "headless;music"
        ege_music_contract_test.cpp)
    ege_add_native_test(ege_native_camera_unopened native.camera_unopened "headless;camera"
        camera_unopened_test.cpp)
    target_compile_definitions(ege_native_camera_unopened PRIVATE
        EGE_TEST_CAMERA_COMPILED=$<BOOL:${EGE_ENABLE_CAMERA_CAPTURE}>)
    set_tests_properties(native.ege_music_contract native.camera_unopened PROPERTIES TIMEOUT 15)
    return()
endif()

ege_add_native_test(ege_native_pixel_surface native.pixel_surface "headless;pixel"
    pixel_surface_test.cpp)

ege_add_native_test(ege_native_raster_image_contract
    native.ege_raster_image_contract "headless;pixel;primitives;image;putimage;codec"
    ege_raster_image_contract_test.cpp)

ege_add_native_test(ege_native_text_utility_contract
    native.ege_text_utility_contract "headless;utility;text;color"
    ege_text_utility_contract_test.cpp)

ege_add_native_test(ege_native_enhanced_api_contract
    native.ege_enhanced_api_contract "headless;path;primitives"
    ege_enhanced_api_contract_test.cpp)

ege_add_native_test(ege_native_stroke_tile_contract
    native.stroke_tile_contract "headless;primitives"
    stroke_tile_contract_test.cpp)
add_test(NAME native.stroke_degenerate_bevel_crop
    COMMAND ege_native_stroke_tile_contract --degenerate-bevel-crop)
add_test(NAME native.stroke_large_outline
    COMMAND ege_native_stroke_tile_contract --large-outline)
set_tests_properties(native.stroke_degenerate_bevel_crop native.stroke_large_outline
    PROPERTIES LABELS "native;headless;primitives")
# This bounded guard has ample headroom over the tiled implementation's
# tens-of-milliseconds runtime; the original full scan needed many seconds.
set_tests_properties(native.stroke_large_outline PROPERTIES TIMEOUT 10)

ege_add_native_test(ege_native_fill_index_contract
    native.fill_index_contract "headless;primitives"
    fill_index_contract_test.cpp)
add_test(NAME native.fill_large_roundrect
    COMMAND ege_native_fill_index_contract --large-fill)
set_tests_properties(native.fill_large_roundrect PROPERTIES
    LABELS "native;headless;primitives" TIMEOUT 10)

ege_add_native_test(ege_native_api_smoke native.ege_api_smoke "headless;pixel;codec"
    ege_api_smoke.cpp)
set_tests_properties(native.ege_api_smoke PROPERTIES
    ENVIRONMENT "EGE_HEADLESS=1"
    TIMEOUT 15)

if(APPLE)
    ege_add_native_test(ege_native_music_contract
        native.ege_music_contract "headless;music"
        ege_music_contract_test.cpp)
endif()

if(APPLE AND EGE_RESOLVED_BACKEND STREQUAL "COREGRAPHICS")
    _ege_find_required_framework(EGE_TEST_COREGRAPHICS_FRAMEWORK CoreGraphics)
    _ege_find_required_framework(EGE_TEST_APPKIT_FRAMEWORK AppKit)

    ege_add_native_test(ege_native_public_objcxx_headers
        native.public_objcxx_headers "headless;headers"
        public_headers_objcxx_main.cpp
        public_close_callback_appkit.mm
        public_headers_appkit_first.mm)
    target_link_libraries(ege_native_public_objcxx_headers PRIVATE
        "${EGE_TEST_APPKIT_FRAMEWORK}"
        "${EGE_TEST_COREGRAPHICS_FRAMEWORK}")
    ege_enable_objc_arc(ege_native_public_objcxx_headers)

    ege_add_native_test(ege_native_coregraphics_surface
        native.coregraphics_surface "headless;pixel"
        coregraphics_surface_test.cpp)
    target_link_libraries(ege_native_coregraphics_surface PRIVATE
        "${EGE_TEST_COREGRAPHICS_FRAMEWORK}")

    ege_add_native_test(ege_native_coregraphics_render_target
        native.coregraphics_render_target "headless;primitives"
        coregraphics_render_target_test.cpp)
    target_link_libraries(ege_native_coregraphics_render_target PRIVATE
        "${EGE_TEST_COREGRAPHICS_FRAMEWORK}")

    target_link_libraries(ege_native_api_smoke PRIVATE
        "${EGE_TEST_COREGRAPHICS_FRAMEWORK}")

    if(EGE_ENABLE_WINDOW_TESTS)
        message(WARNING
            "EGE_ENABLE_WINDOW_TESTS=ON: native tests will create visible windows")
        _ege_find_required_framework(EGE_TEST_COREFOUNDATION_FRAMEWORK CoreFoundation)

        ege_add_native_test(ege_native_mac_window_smoke native.mac_window_smoke "window"
            mac_window_smoke.mm)
        target_link_libraries(ege_native_mac_window_smoke PRIVATE
            "${EGE_TEST_APPKIT_FRAMEWORK}"
            "${EGE_TEST_COREGRAPHICS_FRAMEWORK}")
        ege_enable_objc_arc(ege_native_mac_window_smoke)
        set_tests_properties(native.mac_window_smoke PROPERTIES
            RUN_SERIAL TRUE
            SKIP_RETURN_CODE 77
            TIMEOUT 15)

        add_executable(ege_native_expected_exit_runner expected_exit_runner.cpp)
        target_compile_features(ege_native_expected_exit_runner PRIVATE cxx_std_17)

        add_executable(ege_native_public_close_callback_contract
            public_close_callback_smoke.cpp
            public_close_callback_appkit.mm
            public_headers_appkit_first.mm)
        target_compile_features(ege_native_public_close_callback_contract
            PRIVATE cxx_std_17)
        target_link_libraries(ege_native_public_close_callback_contract PRIVATE
            xege
            "${EGE_TEST_APPKIT_FRAMEWORK}"
            "${EGE_TEST_COREGRAPHICS_FRAMEWORK}")
        ege_enable_objc_arc(ege_native_public_close_callback_contract)
        add_test(NAME native.public_close_callback_contract
            COMMAND ege_native_expected_exit_runner
                $<TARGET_FILE:ege_native_public_close_callback_contract> 42)
        set_tests_properties(native.public_close_callback_contract PROPERTIES
            LABELS "native;window;lifecycle"
            RUN_SERIAL TRUE
            SKIP_RETURN_CODE 77
            TIMEOUT 15)

        ege_add_native_test(ege_native_public_reinitialize_window
            native.public_reinitialize_window "window;lifecycle"
            public_reinitialize_window.cpp public_reinitialize_window_appkit.mm)
        target_link_libraries(ege_native_public_reinitialize_window PRIVATE
            "${EGE_TEST_APPKIT_FRAMEWORK}" "${EGE_TEST_COREGRAPHICS_FRAMEWORK}")
        ege_enable_objc_arc(ege_native_public_reinitialize_window)
        set_tests_properties(native.public_reinitialize_window PROPERTIES
            RUN_SERIAL TRUE SKIP_RETURN_CODE 77 TIMEOUT 15
            PASS_REGULAR_EXPRESSION "Public closegraph/re-init contract passed")

        add_executable(ege_native_demo_launch_smoke demo_launch_smoke.mm)
        target_compile_features(ege_native_demo_launch_smoke PRIVATE cxx_std_17)
        ege_enable_objc_arc(ege_native_demo_launch_smoke)
        target_link_libraries(ege_native_demo_launch_smoke PRIVATE
            "${EGE_TEST_APPKIT_FRAMEWORK}"
            "${EGE_TEST_COREFOUNDATION_FRAMEWORK}"
            "${EGE_TEST_COREGRAPHICS_FRAMEWORK}")
    endif()
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND EGE_RESOLVED_BACKEND STREQUAL "CAIRO")
    ege_add_native_test(ege_native_cairo_render_target
        native.cairo_render_target "headless;primitives"
        cairo_render_target_test.cpp)
    target_link_libraries(ege_native_cairo_render_target PRIVATE
        PkgConfig::EGE_CAIRO)

    if(EGE_ENABLE_WINDOW_TESTS)
        ege_add_native_test(ege_native_linux_window_smoke
            native.linux_window_smoke "window"
            linux_window_smoke.cpp)
        target_link_libraries(ege_native_linux_window_smoke PRIVATE
            PkgConfig::EGE_X11)
        set_tests_properties(native.linux_window_smoke PROPERTIES
            RUN_SERIAL TRUE
            TIMEOUT 15)

        ege_add_native_test(ege_native_public_reinitialize_window
            native.public_reinitialize_window "window;lifecycle"
            public_reinitialize_window.cpp)
        target_link_libraries(ege_native_public_reinitialize_window PRIVATE PkgConfig::EGE_X11)
        set_tests_properties(native.public_reinitialize_window PROPERTIES
            RUN_SERIAL TRUE SKIP_RETURN_CODE 77 TIMEOUT 15
            PASS_REGULAR_EXPRESSION "Public closegraph/re-init contract passed")
    endif()

    if(EGE_ENABLE_CAMERA_TESTS)
        if(NOT EGE_ENABLE_CAMERA_CAPTURE)
            message(FATAL_ERROR
                "EGE_ENABLE_CAMERA_TESTS=ON requires EGE_ENABLE_CAMERA_CAPTURE=ON")
        endif()

        add_library(ege_native_fake_v4l2 SHARED fake_v4l2_preload.cpp)
        target_compile_features(ege_native_fake_v4l2 PRIVATE cxx_std_17)
        target_link_libraries(ege_native_fake_v4l2 PRIVATE ${CMAKE_DL_LIBS})

        add_executable(ege_native_camera_capture_virtual
            ege_camera_capture_virtual_test.cpp)
        target_compile_features(ege_native_camera_capture_virtual PRIVATE cxx_std_17)
        target_include_directories(ege_native_camera_capture_virtual PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}")
        target_compile_definitions(ege_native_camera_capture_virtual PRIVATE
            EGE_TEST_ARTIFACT_DIR="${_ege_native_artifacts}/native.ege_camera_capture_virtual")
        target_link_libraries(ege_native_camera_capture_virtual PRIVATE xege)

        add_test(NAME native.ege_camera_capture_virtual
            COMMAND "${CMAKE_COMMAND}" -E env
                "EGE_TEST_V4L2_PATH=/dev/video99"
                "LD_PRELOAD=$<TARGET_FILE:ege_native_fake_v4l2>"
                "$<TARGET_FILE:ege_native_camera_capture_virtual>")
        set_tests_properties(native.ege_camera_capture_virtual PROPERTIES
            LABELS "native;camera;virtual"
            RUN_SERIAL TRUE
            TIMEOUT 15)
    endif()
endif()
