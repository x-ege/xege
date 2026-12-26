if(NOT DEFINED EGE_EXIT_PROGRAM)
    message(FATAL_ERROR "EGE_EXIT_PROGRAM is required")
endif()

set(ENV{EGE_HEADLESS} 1)
foreach(_ege_exit_mode return closegraph)
    string(TIMESTAMP _ege_exit_started "%s")
    # Keep progress on stderr visible to CTest even if the process times out.
    execute_process(
        COMMAND "${EGE_EXIT_PROGRAM}" "${_ege_exit_mode}"
        OUTPUT_VARIABLE _ege_exit_completed
        OUTPUT_STRIP_TRAILING_WHITESPACE
        RESULT_VARIABLE _ege_exit_result)
    string(TIMESTAMP _ege_exit_finished "%s")
    math(EXPR _ege_exit_elapsed "${_ege_exit_finished} - ${_ege_exit_started}")
    message(STATUS "${_ege_exit_mode}: exit=${_ege_exit_result}, elapsed=${_ege_exit_elapsed}s")
    if(NOT "${_ege_exit_result}" STREQUAL "42")
        message(FATAL_ERROR
            "${_ege_exit_mode}: expected application exit 42, got ${_ege_exit_result}")
    endif()
    if(NOT "${_ege_exit_completed}" STREQUAL "${_ege_exit_mode}")
        message(FATAL_ERROR "${_ege_exit_mode}: unexpected completion marker '${_ege_exit_completed}'")
    endif()
endforeach()
