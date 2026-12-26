cmake_minimum_required(VERSION 3.13)


# 设置静态库搜索路径
if(MSVC)
    # 设置 MSVC 编译选项, 当版本大于 vs2019 时, 使用 c++17 标准.
    set(CPP_COMPILE_OPTIONS "/std:c++17")

    if(MSVC_VERSION GREATER_EQUAL 1950)
        # vs2026 以上, 静态库是兼容的.
        if(CMAKE_CL_64)
            set(osLibDir "vs2026/x64")
        else()
            set(osLibDir "vs2026/x86")
        endif()
    elseif(MSVC_VERSION GREATER_EQUAL 1930)
        # vs2022 以上, 静态库是兼容的.
        if(CMAKE_CL_64)
            set(osLibDir "vs2022/x64")
        else()
            set(osLibDir "vs2022/x86")
        endif()
    elseif(MSVC_VERSION GREATER_EQUAL 1920)
        # vs2019 以上, 静态库是兼容的.
        if(CMAKE_CL_64)
            set(osLibDir "vs2019/x64")
        else()
            set(osLibDir "vs2019/x86")
        endif()
    elseif(MSVC_VERSION GREATER_EQUAL 1910)
        # vs2017
        if(CMAKE_CL_64)
            set(osLibDir "vs2017/x64")
        else()
            set(osLibDir "vs2017/x86")
        endif()

        # 设置 MSVC 编译选项, 当版本为 vs2017 时, 使用 c++14 标准.
        set(CPP_COMPILE_OPTIONS "/std:c++14")
    elseif(MSVC_VERSION GREATER_EQUAL 1900)
        # vs2015
        if(CMAKE_CL_64)
            set(osLibDir "vs2015/x64")
        else()
            set(osLibDir "vs2015/x86")
        endif()

        # 设置 MSVC 编译选项, 当版本为 vs2015 时, 使用 c++14 标准.
        set(CPP_COMPILE_OPTIONS "/std:c++14")
    elseif(MSVC_VERSION GREATER_EQUAL 1600)
        if(MSVC_VERSION GREATER_EQUAL 1700)
            message(WARNING "You are using vs2012/vs2013, which is not tested, please use vs2010, vs2015 or later version of MSVC compiler.")
        endif()

        # vs2010
        if(CMAKE_CL_64)
            set(osLibDir "vs2010/x64")
        else()
            set(osLibDir "vs2010/x86")
        endif()

    else()
        message(FATAL_ERROR "Your MSVC version is too old. Please use a modern version of MSVC compiler.")
    endif()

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
    if(CMAKE_HOST_APPLE)
        message(FATAL_ERROR
            "The macOS MinGW prebuilt package was retired. Build natively with "
            "AppleClang, or use an older EGE release for that workflow.")
    elseif(CMAKE_HOST_UNIX)
        set(osLibDir "mingw-w64-debian")
    else()
        set(osLibDir "mingw64")
    endif()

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
