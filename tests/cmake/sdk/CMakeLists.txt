cmake_minimum_required(VERSION 3.13)

if(CMAKE_HOST_APPLE AND NOT CMAKE_TOOLCHAIN_FILE AND NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version")
endif()

project(ege-sdk-consumer LANGUAGES CXX)

set(EGE_SDK_ROOT "" CACHE PATH "Root of the extracted EGE SDK")
set(EGE_SDK_LIBRARY "" CACHE STRING "Static library path relative to EGE_SDK_ROOT")
if(NOT EGE_SDK_ROOT OR NOT EGE_SDK_LIBRARY OR IS_ABSOLUTE "${EGE_SDK_LIBRARY}")
    message(FATAL_ERROR "Set EGE_SDK_ROOT and a package-relative EGE_SDK_LIBRARY")
endif()
get_filename_component(_ege_sdk_root "${EGE_SDK_ROOT}" REALPATH)
get_filename_component(_ege_sdk_library "${_ege_sdk_root}/${EGE_SDK_LIBRARY}" REALPATH)
file(RELATIVE_PATH _ege_sdk_relative_library "${_ege_sdk_root}" "${_ege_sdk_library}")
if(_ege_sdk_relative_library MATCHES "^\\.\\.(/|$)" OR IS_ABSOLUTE "${_ege_sdk_relative_library}")
    message(FATAL_ERROR "EGE_SDK_LIBRARY must remain inside EGE_SDK_ROOT")
endif()
if(NOT EXISTS "${_ege_sdk_root}/include/graphics.h")
    message(FATAL_ERROR "SDK public header not found: ${_ege_sdk_root}/include/graphics.h")
endif()
if(NOT EXISTS "${_ege_sdk_library}" OR IS_DIRECTORY "${_ege_sdk_library}")
    message(FATAL_ERROR "SDK static library not found: ${_ege_sdk_library}")
endif()

add_library(ege_sdk STATIC IMPORTED)
set_target_properties(ege_sdk PROPERTIES
    IMPORTED_LOCATION "${_ege_sdk_library}"
    INTERFACE_INCLUDE_DIRECTORIES "${_ege_sdk_root}/include")

if(WIN32)
    target_link_libraries(ege_sdk INTERFACE
        gdiplus gdi32 user32 imm32 msimg32 ole32 oleaut32 winmm uuid
        mf mfplat mfreadwrite mfuuid shlwapi propsys)
elseif(APPLE)
    foreach(framework IN ITEMS
            AppKit CoreGraphics CoreText ImageIO Foundation AVFoundation
            CoreVideo CoreMedia Accelerate AVFAudio AudioToolbox)
        find_library(EGE_SDK_${framework}_FRAMEWORK NAMES ${framework})
        if(NOT EGE_SDK_${framework}_FRAMEWORK)
            message(FATAL_ERROR "Required macOS framework '${framework}' was not found")
        endif()
        target_link_libraries(ege_sdk INTERFACE "${EGE_SDK_${framework}_FRAMEWORK}")
    endforeach()
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(EGE_SDK_CAIRO REQUIRED IMPORTED_TARGET cairo)
    pkg_check_modules(EGE_SDK_X11 REQUIRED IMPORTED_TARGET x11)
    find_package(Threads REQUIRED)
    target_link_libraries(ege_sdk INTERFACE
        PkgConfig::EGE_SDK_CAIRO PkgConfig::EGE_SDK_X11 Threads::Threads)
else()
    message(FATAL_ERROR "Unsupported SDK target: ${CMAKE_SYSTEM_NAME}")
endif()

add_executable(ege_sdk_consumer sdk_consumer.cpp)
set_target_properties(ege_sdk_consumer PROPERTIES
    CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_definitions(ege_sdk_consumer PRIVATE
    EGE_GRAPH_NO_LIB SHOW_CONSOLE=1 NOMINMAX)
if(MSVC)
    target_compile_options(ege_sdk INTERFACE /Zc:__cplusplus)
elseif(MINGW)
    target_compile_definitions(ege_sdk INTERFACE _FORTIFY_SOURCE=0)
    target_link_options(ege_sdk INTERFACE -static -static-libgcc -static-libstdc++)
endif()
target_link_libraries(ege_sdk_consumer PRIVATE ege_sdk)

enable_testing()
add_test(NAME sdk.consumer COMMAND ege_sdk_consumer)
set_tests_properties(sdk.consumer PROPERTIES LABELS "sdk;headless" TIMEOUT 15)

if(WIN32 AND EGE_BUILD_TEST AND EGE_ENABLE_PERFORMANCE_TESTS)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${_ege_sdk_root}/include/ege.h" "${_ege_sdk_library}")
    foreach(header IN ITEMS graphics.h ege.h ege/stdint.h)
        get_filename_component(_header "${_ege_sdk_root}/include/${header}" REALPATH)
        file(RELATIVE_PATH _relative "${_ege_sdk_root}" "${_header}")
        if(NOT EXISTS "${_header}" OR IS_DIRECTORY "${_header}"
                OR IS_ABSOLUTE "${_relative}" OR _relative MATCHES "^\\.\\.(/|$)")
            message(FATAL_ERROR "Missing or external SDK header: ${header}")
        endif()
    endforeach()
    file(STRINGS "${_ege_sdk_root}/include/ege.h" _version_line
        REGEX "^#define[ \t]+EGE_VERSION[ \t]+\"[0-9]+\\.[0-9]+\"")
    string(REGEX MATCH "[0-9]+\\.[0-9]+" _version "${_version_line}")
    if(NOT _version)
        message(FATAL_ERROR "Missing EGE_VERSION in SDK header")
    endif()
    file(SHA256 "${_ege_sdk_library}" _digest)
    set(_ege_perf_sdk_id "${_version}@${_digest}")
    set(EGE_RESOLVED_BACKEND GDI)
    add_subdirectory(../../performance performance-build)
endif()
