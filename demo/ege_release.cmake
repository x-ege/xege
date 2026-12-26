cmake_minimum_required(VERSION 3.13)
include("${CMAKE_CURRENT_SOURCE_DIR}/../cmake/EgePrebuiltToolchain.cmake")


# 设置静态库搜索路径
if(MSVC)
    ege_select_msvc_prebuilt("${CMAKE_CURRENT_SOURCE_DIR}/../Release/lib" osLibDir)
    set(CPP_COMPILE_OPTIONS "/std:c++17")

    # MSVC 通过头文件的 #pragma comment(lib, ...) 自动选择 Debug/Release 库
    # 这里只需设置库搜索路径
    add_library(xege INTERFACE)
    target_link_directories(xege INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/../Release/lib/${osLibDir})
    target_link_libraries(xege INTERFACE mf mfplat mfreadwrite mfuuid shlwapi propsys)

    target_compile_options(xege INTERFACE
        /source-charset:utf-8
        /MP
        /D__STDC_LIMIT_MACROS
        /D_USE_MATH_DEFINES
        /Zc:__cplusplus
        ${CPP_COMPILE_OPTIONS}
        "$<$<CONFIG:DEBUG>:/DDEBUG>"
        "$<$<CONFIG:RELEASE>:/DNDEBUG>"
        "$<$<CONFIG:RELWITHDEBINFO>:/DNDEBUG>"
        "$<$<CONFIG:MINSIZEREL>:/DNDEBUG>")
    target_link_options(xege INTERFACE
        "$<$<CONFIG:RELEASE>:/OPT:REF>"
        "$<$<CONFIG:RELWITHDEBINFO>:/OPT:REF>"
        "$<$<CONFIG:MINSIZEREL>:/OPT:REF>")
endif()

if(APPLE AND CMAKE_CXX_COMPILER_ID MATCHES "AppleClang|Clang")
    # lib/macOS is the native AppleClang/Core Graphics package. The former
    # macOS-hosted MinGW/Windows archive is no longer published.
    set(osLibDir "macOS")
    add_library(xege STATIC IMPORTED)
    set_target_properties(xege PROPERTIES IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/../Release/lib/${osLibDir}/libgraphics.a)
    target_link_options(xege INTERFACE
        "$<$<CONFIG:RELEASE>:-Wl,-dead_strip>"
        "$<$<CONFIG:RELWITHDEBINFO>:-Wl,-dead_strip>"
        "$<$<CONFIG:MINSIZEREL>:-Wl,-dead_strip>")

    foreach(framework
            AppKit CoreGraphics CoreText ImageIO Foundation AVFoundation
            CoreVideo CoreMedia Accelerate AVFAudio AudioToolbox)
        find_library(EGE_RELEASE_${framework}_FRAMEWORK NAMES ${framework})
        if(NOT EGE_RELEASE_${framework}_FRAMEWORK)
            message(FATAL_ERROR
                "Required macOS framework '${framework}' was not found")
        endif()
        target_link_libraries(xege INTERFACE
            "${EGE_RELEASE_${framework}_FRAMEWORK}")
    endforeach()
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    if(NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64|AMD64)$")
        message(FATAL_ERROR "The release ships native Linux x86_64 only; build from source on this architecture.")
    endif()
    set(osLibDir "linux/x86_64")
    set(_ege_linux_archive "${CMAKE_CURRENT_SOURCE_DIR}/../Release/lib/${osLibDir}/libgraphics.a")
    if(NOT EXISTS "${_ege_linux_archive}")
        message(FATAL_ERROR "Native Linux XEGE library not found: ${_ege_linux_archive}")
    endif()
    add_library(xege STATIC IMPORTED)
    set_target_properties(xege PROPERTIES IMPORTED_LOCATION "${_ege_linux_archive}")
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(EGE_CAIRO REQUIRED IMPORTED_TARGET cairo)
    pkg_check_modules(EGE_X11 REQUIRED IMPORTED_TARGET x11)
    find_package(Threads REQUIRED)
    target_link_libraries(xege INTERFACE PkgConfig::EGE_CAIRO PkgConfig::EGE_X11 Threads::Threads)
elseif(MINGW AND CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    ege_select_mingw_prebuilt("${CMAKE_CURRENT_SOURCE_DIR}/../Release/lib" osLibDir)

    add_library(xege STATIC IMPORTED)
    set_target_properties(xege PROPERTIES IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/../Release/lib/${osLibDir}/libgraphics.a)

    target_compile_options(xege INTERFACE -D_FORTIFY_SOURCE=0)
    target_link_options(xege INTERFACE
        -mwindows -static -static-libgcc -static-libstdc++
        "$<$<CONFIG:RELEASE>:-Wl,--gc-sections>"
        "$<$<CONFIG:RELWITHDEBINFO>:-Wl,--gc-sections>"
        "$<$<CONFIG:MINSIZEREL>:-Wl,--gc-sections>")
    target_link_libraries(xege INTERFACE gdiplus gdi32 imm32 msimg32 ole32 oleaut32 winmm uuid
        mf mfplat mfreadwrite mfuuid shlwapi propsys)
elseif(NOT MSVC)
    message(FATAL_ERROR
        "No prebuilt EGE package is available for ${CMAKE_SYSTEM_NAME} / "
        "${CMAKE_CXX_COMPILER_ID}. Use the source build or select an explicit "
        "Windows toolchain.")
endif()

target_include_directories(xege INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/../include)
