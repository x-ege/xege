# Keep the benchmark revision separate from the library being measured.
if(NOT EGE_PERF_REVISION)
    execute_process(COMMAND git rev-parse --verify HEAD
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        OUTPUT_VARIABLE EGE_PERF_REVISION OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(NOT EGE_PERF_REVISION)
        set(EGE_PERF_REVISION "unversioned")
    endif()
endif()

if(DEFINED _ege_perf_sdk_id)
    set(_ege_perf_target ege_sdk)
    set(_ege_perf_library "${_ege_perf_sdk_id}")
else()
    set(_ege_perf_target xege)
    set(_ege_perf_library "${EGE_PERF_REVISION}")
endif()

add_library(ege_perf_record STATIC record.cpp)
set_target_properties(ege_perf_record PROPERTIES
    CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_definitions(ege_perf_record PRIVATE
    EGE_PERF_CONFIG="$<CONFIG>"
    EGE_PERF_REVISION="${EGE_PERF_REVISION}"
    EGE_PERF_LIBRARY="${_ege_perf_library}"
    EGE_PERF_BACKEND="${EGE_RESOLVED_BACKEND}"
    EGE_PERF_COMPILER="${CMAKE_CXX_COMPILER_ID}-${CMAKE_CXX_COMPILER_VERSION}"
    EGE_PERF_FLAGS="${CMAKE_CXX_FLAGS} ${CMAKE_CXX_FLAGS_RELEASE}")
if(WIN32)
    target_compile_definitions(ege_perf_record PRIVATE NOMINMAX)
    target_link_libraries(ege_perf_record PRIVATE psapi)
endif()

add_executable(ege_performance_record_check EXCLUDE_FROM_ALL record_test.cpp)
set_target_properties(ege_performance_record_check PROPERTIES
    CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_link_libraries(ege_performance_record_check PRIVATE ege_perf_record)

function(ege_add_benchmark kind)
    set(target ege_${kind}_benchmark)
    add_executable(${target} ${kind}_benchmark.cpp)
    set_target_properties(${target} PROPERTIES
        CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../common")
    target_link_libraries(${target} PRIVATE ege_perf_record ${_ege_perf_target})
    if(WIN32)
        target_compile_definitions(${target} PRIVATE EGE_GRAPH_NO_LIB NOMINMAX SHOW_CONSOLE=1)
    endif()
endfunction()

function(ege_register_benchmark kind name)
    add_test(NAME performance.${name} COMMAND ege_${kind}_benchmark ${ARGN}
        CONFIGURATIONS Release WORKING_DIRECTORY "${CMAKE_BINARY_DIR}")
    set_tests_properties(performance.${name} PROPERTIES
        LABELS "performance;${kind}" RUN_SERIAL TRUE TIMEOUT 120)
endfunction()

ege_add_benchmark(offscreen)
foreach(size IN ITEMS 1080p 4k)
    ege_register_benchmark(offscreen copy.${size} copy ${size})
    ege_register_benchmark(offscreen alpha.${size} alpha ${size})
endforeach()

if(EGE_ENABLE_WINDOW_TESTS)
    ege_add_benchmark(window)
    if(APPLE)
        target_sources(ege_window_benchmark PRIVATE window_environment_macos.mm)
        set_target_properties(ege_window_benchmark PROPERTIES
            OBJCXX_STANDARD 17 OBJCXX_STANDARD_REQUIRED YES OBJCXX_EXTENSIONS NO)
        target_compile_options(ege_window_benchmark PRIVATE "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>")
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        target_link_libraries(ege_window_benchmark PRIVATE PkgConfig::EGE_X11)
    endif()
    foreach(size IN ITEMS 1080p 4k)
        ege_register_benchmark(window window.${size} ${size})
        set_tests_properties(performance.window.${size} PROPERTIES SKIP_RETURN_CODE 77)
    endforeach()
endif()
