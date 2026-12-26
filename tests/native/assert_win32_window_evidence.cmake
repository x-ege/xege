if(NOT DEFINED EGE_WIN_GUI_PROGRAM OR NOT DEFINED EGE_WIN_GUI_CAPTURE)
    message(FATAL_ERROR "Program and capture path are required")
endif()
get_filename_component(_capture_dir "${EGE_WIN_GUI_CAPTURE}" DIRECTORY)
file(MAKE_DIRECTORY "${_capture_dir}")
file(REMOVE "${EGE_WIN_GUI_CAPTURE}")
execute_process(
    COMMAND "${EGE_WIN_GUI_PROGRAM}" "${EGE_WIN_GUI_CAPTURE}"
    RESULT_VARIABLE _ege_gui_result
    TIMEOUT 20)
if("${_ege_gui_result}" STREQUAL "77")
    message(FATAL_ERROR "EGE_WIN_GUI_NO_DISPLAY: no GUI evidence; not a passing test")
endif()
if(NOT "${_ege_gui_result}" STREQUAL "42")
    message(FATAL_ERROR "Expected Win32 GUI evidence exit status 42, got ${_ege_gui_result}")
endif()
if(NOT EXISTS "${EGE_WIN_GUI_CAPTURE}")
    message(FATAL_ERROR "Win32 GUI window capture was not generated")
endif()
