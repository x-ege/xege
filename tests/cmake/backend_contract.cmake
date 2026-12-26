if(NOT DEFINED EGE_SOURCE_DIR
        OR NOT DEFINED EGE_CONTRACT_BINARY_DIR
        OR NOT DEFINED EGE_EXPECTED_BACKEND)
    message(FATAL_ERROR
        "backend_contract.cmake requires EGE_SOURCE_DIR, "
        "EGE_CONTRACT_BINARY_DIR, and EGE_EXPECTED_BACKEND")
endif()

file(REMOVE_RECURSE "${EGE_CONTRACT_BINARY_DIR}")

set(_ege_common_configure_args
    -DEGE_BUILD_DEMO=OFF
    -DEGE_BUILD_TEST=OFF
    -DEGE_BUILD_TEMP=OFF
    -DEGE_ENABLE_CAMERA_CAPTURE=OFF
)

# Both fresh builds must use the toolchain that registered this test. In
# particular, Ninja can otherwise pick cl.exe in a MinGW build on Windows.
if(EGE_GENERATOR)
    list(APPEND _ege_common_configure_args -G "${EGE_GENERATOR}")
endif()
if(EGE_GENERATOR_PLATFORM)
    list(APPEND _ege_common_configure_args -A "${EGE_GENERATOR_PLATFORM}")
endif()
if(EGE_GENERATOR_TOOLSET)
    list(APPEND _ege_common_configure_args -T "${EGE_GENERATOR_TOOLSET}")
endif()
if(EGE_TOOLCHAIN_FILE)
    list(APPEND _ege_common_configure_args "-DCMAKE_TOOLCHAIN_FILE=${EGE_TOOLCHAIN_FILE}")
endif()
if(EGE_GENERATOR MATCHES "Ninja|Makefiles")
    foreach(_tool IN ITEMS MAKE_PROGRAM C_COMPILER CXX_COMPILER)
        if(EGE_${_tool})
            list(APPEND _ege_common_configure_args "-DCMAKE_${_tool}=${EGE_${_tool}}")
        endif()
    endforeach()
endif()

set(_ege_configure_command
    "${CMAKE_COMMAND}"
    -S "${EGE_SOURCE_DIR}"
    -B "${EGE_CONTRACT_BINARY_DIR}"
    ${_ege_common_configure_args}
    -DEGE_DEFAULT_BACKEND=AUTO
)

execute_process(
    COMMAND ${_ege_configure_command}
    RESULT_VARIABLE _ege_configure_result
    OUTPUT_VARIABLE _ege_configure_stdout
    ERROR_VARIABLE _ege_configure_stderr
)
if(NOT _ege_configure_result EQUAL 0)
    message(FATAL_ERROR
        "Fresh AUTO configure failed (${_ege_configure_result}).\n"
        "stdout:\n${_ege_configure_stdout}\n"
        "stderr:\n${_ege_configure_stderr}")
endif()

file(READ "${EGE_CONTRACT_BINARY_DIR}/CMakeCache.txt" _ege_cache)
string(REGEX MATCH
    "(^|\n)EGE_RESOLVED_BACKEND:INTERNAL=${EGE_EXPECTED_BACKEND}(\n|$)"
    _ege_backend_match "${_ege_cache}")
if(_ege_backend_match STREQUAL "")
    message(FATAL_ERROR
        "AUTO resolved to an unexpected backend. Expected "
        "${EGE_EXPECTED_BACKEND}.\n${_ege_cache}")
endif()

set(_ege_invalid_binary_dir "${EGE_CONTRACT_BINARY_DIR}-invalid")
file(REMOVE_RECURSE "${_ege_invalid_binary_dir}")
set(_ege_invalid_configure_command
    "${CMAKE_COMMAND}"
    -S "${EGE_SOURCE_DIR}"
    -B "${_ege_invalid_binary_dir}"
    ${_ege_common_configure_args}
    -DEGE_DEFAULT_BACKEND=NOT_A_BACKEND
)

execute_process(
    COMMAND ${_ege_invalid_configure_command}
    RESULT_VARIABLE _ege_invalid_result
    OUTPUT_QUIET
    ERROR_QUIET
)
if(_ege_invalid_result EQUAL 0)
    message(FATAL_ERROR "An invalid backend unexpectedly configured successfully")
endif()
