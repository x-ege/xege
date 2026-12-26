if(NOT DEFINED EGE_EXIT_PROGRAM)
    message(FATAL_ERROR "EGE_EXIT_PROGRAM is required")
endif()
if(NOT DEFINED EGE_EXIT_MODE)
    set(EGE_EXIT_MODE return)
endif()
if(NOT EGE_EXIT_MODE STREQUAL "return" AND NOT EGE_EXIT_MODE STREQUAL "closegraph")
    message(FATAL_ERROR "EGE_EXIT_MODE must be return or closegraph")
endif()

# Avoid wrapper processes between CMake and the tested executable.
set(ENV{EGE_HEADLESS} 1)
string(TIMESTAMP _ege_exit_started "%s" UTC)
execute_process(
    COMMAND "${EGE_EXIT_PROGRAM}" "${EGE_EXIT_MODE}"
    TIMEOUT 10
    RESULT_VARIABLE _ege_exit_result
    OUTPUT_VARIABLE _ege_exit_output
    ERROR_VARIABLE _ege_exit_error)
string(TIMESTAMP _ege_exit_finished "%s" UTC)
math(EXPR _ege_exit_seconds "${_ege_exit_finished} - ${_ege_exit_started}")
message(STATUS
    "EGE ${EGE_EXIT_MODE}: result=${_ege_exit_result}, elapsed=${_ege_exit_seconds}s\n"
    "stdout:\n${_ege_exit_output}stderr:\n${_ege_exit_error}")
if(NOT "${_ege_exit_result}" STREQUAL "42")
    message(FATAL_ERROR
        "EGE replaced the application's exit status; expected 42, got ${_ege_exit_result}")
endif()

set(_ege_exit_stages "initgraph begin" "initgraph complete")
if(EGE_EXIT_MODE STREQUAL "closegraph")
    list(APPEND _ege_exit_stages "closegraph begin" "closegraph complete")
endif()
list(APPEND _ege_exit_stages "return 42")
set(_ege_exit_previous -1)
foreach(_ege_exit_stage IN LISTS _ege_exit_stages)
    string(FIND "\n${_ege_exit_output}\n" "\n${EGE_EXIT_MODE}: ${_ege_exit_stage}\n" _ege_exit_position)
    if(_ege_exit_position LESS_EQUAL _ege_exit_previous)
        message(FATAL_ERROR "EGE ${EGE_EXIT_MODE}: missing or out-of-order progress: ${_ege_exit_stage}")
    endif()
    set(_ege_exit_previous ${_ege_exit_position})
endforeach()
