# 包含EGE头文件目录
include_directories(../include)

# 添加编译定义
add_definitions(-DSHOW_CONSOLE=1)
add_definitions(-DEGE_GRAPH_NO_LIB)
add_definitions(-DNOMINMAX)

# 添加Windows系统库
set(SYSTEM_LIBS
    gdi32
    user32
    kernel32
    gdiplus
    ole32
    oleaut32
    uuid
    winmm
)

# 创建测试工具库
add_library(test_framework STATIC
    test_framework.cpp
    test_framework.h
    image_generator.cpp
    image_generator.h
    performance_timer.cpp
    performance_timer.h
)

target_compile_features(test_framework PUBLIC cxx_std_17)
target_link_libraries(test_framework ${SYSTEM_LIBS})

if(MSVC)
    target_compile_options(test_framework PUBLIC
        /Zc:__cplusplus
    )
endif()

# 添加测试可执行文件的宏
macro(add_test_executable name source)
    add_executable(${name} ${source})
    target_link_libraries(${name}
        test_framework
        xege
        ${SYSTEM_LIBS}
    )
    
    if(MSVC)
        if(MSVC_VERSION GREATER_EQUAL 1900) # MSVC 2015 及以上支持 /utf-8
            target_compile_options(${name} PRIVATE /utf-8)
        endif()
    endif()
endmacro()

# 主性能测试程序
add_test_executable(putimage_performance_test tests/putimage_performance_test.cpp)

# 单独的测试用例
add_test_executable(putimage_basic_test tests/putimage_basic_test.cpp)
add_test_executable(putimage_alphablend_test tests/putimage_alphablend_test.cpp)
add_test_executable(putimage_transparent_test tests/putimage_transparent_test.cpp)
add_test_executable(putimage_rotate_test tests/putimage_rotate_test.cpp)
add_test_executable(putimage_comparison_test tests/putimage_comparison_test.cpp)
add_test_executable(putimage_alphablend_comprehensive_test tests/putimage_alphablend_comprehensive_test.cpp)

# 设置输出目录
set_target_properties(
    putimage_performance_test
    putimage_basic_test
    putimage_alphablend_test
    putimage_transparent_test
    putimage_rotate_test
    putimage_comparison_test
    putimage_alphablend_comprehensive_test
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 创建测试目标
enable_testing()
add_test(NAME putimage_performance COMMAND putimage_performance_test)
add_test(NAME putimage_basic COMMAND putimage_basic_test)
add_test(NAME putimage_alphablend COMMAND putimage_alphablend_test)
add_test(NAME putimage_transparent COMMAND putimage_transparent_test)
add_test(NAME putimage_rotate COMMAND putimage_rotate_test)
add_test(NAME putimage_comparison COMMAND putimage_comparison_test)
add_test(NAME putimage_alphablend_comprehensive COMMAND putimage_alphablend_comprehensive_test)

# These legacy programs print timing data and exercise large image sizes. They
# are useful for manual Windows benchmarking, but they have no deterministic
# correctness assertions and are too slow for the bounded CI smoke gate.
set_tests_properties(
    putimage_performance
    putimage_basic
    putimage_alphablend
    putimage_transparent
    putimage_rotate
    putimage_comparison
    putimage_alphablend_comprehensive
    PROPERTIES LABELS "win32;performance"
)


# The public closegraph/re-init contract needs a real desktop; no GUI is
# opened by default CI. Run alongside the manual Windows GUI acceptance.
if(EGE_ENABLE_WINDOW_TESTS)
    add_test_executable(ege_win32_benchmark_inputs native/win32_benchmark_inputs.cpp)
    target_compile_features(ege_win32_benchmark_inputs PRIVATE cxx_std_17)
    add_test(NAME win32.benchmark_inputs COMMAND ege_win32_benchmark_inputs)
    set_tests_properties(win32.benchmark_inputs PROPERTIES
        RUN_SERIAL TRUE LABELS "win32;window" TIMEOUT 20)

    add_executable(ege_win32_public_reinitialize_window
        native/public_reinitialize_window.cpp)
    target_compile_features(ege_win32_public_reinitialize_window PRIVATE cxx_std_17)
    target_link_libraries(ege_win32_public_reinitialize_window PRIVATE xege)
    add_test(NAME win32.public_reinitialize_window
        COMMAND ege_win32_public_reinitialize_window)
    set_tests_properties(win32.public_reinitialize_window PROPERTIES
        RUN_SERIAL TRUE LABELS "win32;window" SKIP_RETURN_CODE 77 TIMEOUT 15
        PASS_REGULAR_EXPRESSION "Public closegraph/re-init contract passed")

    add_executable(ege_win32_page_flip native/win32_page_flip.cpp)
    target_compile_features(ege_win32_page_flip PRIVATE cxx_std_17)
    target_link_libraries(ege_win32_page_flip PRIVATE xege gdi32 user32)
    add_test(NAME win32.page_flip COMMAND ege_win32_page_flip)
    set_tests_properties(win32.page_flip PROPERTIES
        RUN_SERIAL TRUE LABELS "win32;gui;window" SKIP_RETURN_CODE 77 TIMEOUT 20)

    add_executable(ege_win32_input_messages native/win32_input_messages.cpp)
    target_compile_features(ege_win32_input_messages PRIVATE cxx_std_17)
    target_link_libraries(ege_win32_input_messages PRIVATE xege gdi32 user32)
    add_test(NAME win32.input_messages COMMAND ege_win32_input_messages)
    set_tests_properties(win32.input_messages PROPERTIES
        RUN_SERIAL TRUE LABELS "win32;gui;window" SKIP_RETURN_CODE 77 TIMEOUT 20)

    add_executable(ege_win32_console native/win32_console.cpp)
    target_compile_features(ege_win32_console PRIVATE cxx_std_17)
    target_link_libraries(ege_win32_console PRIVATE xege user32)
    add_test(NAME win32.console COMMAND ege_win32_console)
    set_tests_properties(win32.console PROPERTIES
        RUN_SERIAL TRUE LABELS "win32;gui;window" SKIP_RETURN_CODE 77 TIMEOUT 20)

    add_executable(ege_win32_window_evidence native/win32_window_evidence.cpp)
    target_compile_features(ege_win32_window_evidence PRIVATE cxx_std_17)
    target_link_libraries(ege_win32_window_evidence PRIVATE xege gdi32 user32)
    add_test(NAME win32.window_evidence
        COMMAND "${CMAKE_COMMAND}"
            "-DEGE_WIN_GUI_PROGRAM=$<TARGET_FILE:ege_win32_window_evidence>"
            "-DEGE_WIN_GUI_CAPTURE=${CMAKE_BINARY_DIR}/test-artifacts/win32-window.bmp"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/native/assert_win32_window_evidence.cmake")
    set_tests_properties(win32.window_evidence PROPERTIES
        RUN_SERIAL TRUE LABELS "win32;gui;window" TIMEOUT 25)
endif()
