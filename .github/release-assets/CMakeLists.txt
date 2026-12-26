cmake_minimum_required(VERSION 3.13)

if(CMAKE_HOST_APPLE AND NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING
        "Minimum macOS version supported by the packaged EGE library")
endif()

# Linux and macOS are native by default. To cross-compile a Windows binary,
# provide an explicit MinGW toolchain file before project().
project(ege-demos LANGUAGES CXX)

add_library(ege-common INTERFACE)
target_include_directories(ege-common INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include)

message(STATUS "ege include dir: ${CMAKE_CURRENT_SOURCE_DIR}/include")

# Select by target platform, not host. MinGW is a Windows target only.
if(APPLE AND CMAKE_CXX_COMPILER_ID MATCHES "AppleClang|Clang")
    set(osLibDir "macOS")
    add_library(ege-macos STATIC IMPORTED)
    set_target_properties(ege-macos PROPERTIES
        IMPORTED_LOCATION
            "${CMAKE_CURRENT_SOURCE_DIR}/lib/${osLibDir}/libgraphics.a")
    target_link_libraries(ege-common INTERFACE ege-macos)
    target_link_options(ege-common INTERFACE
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
        target_link_libraries(ege-common INTERFACE
            "${EGE_RELEASE_${framework}_FRAMEWORK}")
    endforeach()
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    if(NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64|AMD64)$")
        message(FATAL_ERROR "This release ships native Linux x86_64 only; build XEGE from source on ${CMAKE_SYSTEM_PROCESSOR}.")
    endif()
    set(osLibDir "linux/x86_64")
    set(_ege_linux_archive "${CMAKE_CURRENT_SOURCE_DIR}/lib/${osLibDir}/libgraphics.a")
    if(NOT EXISTS "${_ege_linux_archive}")
        message(FATAL_ERROR "Native Linux XEGE library not found: ${_ege_linux_archive}")
    endif()
    add_library(ege-linux STATIC IMPORTED)
    set_target_properties(ege-linux PROPERTIES IMPORTED_LOCATION "${_ege_linux_archive}")
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(EGE_CAIRO REQUIRED IMPORTED_TARGET cairo)
    pkg_check_modules(EGE_X11 REQUIRED IMPORTED_TARGET x11)
    find_package(Threads REQUIRED)
    target_link_libraries(ege-common INTERFACE
        ege-linux PkgConfig::EGE_CAIRO PkgConfig::EGE_X11 Threads::Threads)
elseif(MSVC)
    # 设置 MSVC 编译选项, 当版本大于 vs2019 时, 使用 c++17 标准.
    set(CPP_COMPILE_OPTIONS "/std:c++17")

    if(MSVC_VERSION GREATER_EQUAL 1950)
        # VS2026 (speculative - MSVC_VERSION value not confirmed by Microsoft yet)
        # This is forward-looking support; will be updated when VS2026 is officially released
        # Falls back to VS2022 libraries which should be ABI compatible
        if(CMAKE_CL_64)
            set(osLibDir "vs2022/x64")
        else()
            set(osLibDir "vs2022/x86")
        endif()
        message(WARNING "Using VS2026 or newer detected. Using VS2022 libraries for compatibility.")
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
    else()
        message(FATAL_ERROR
            "This release package contains MSVC libraries for VS2019 and "
            "VS2022 only. Build XEGE from source when using an older compiler.")
    endif()

    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/lib/${osLibDir}/graphics.lib")
        if(CMAKE_CL_64)
            set(osLibDir "msvc/x64")
        else()
            set(osLibDir "msvc/x86")
        endif()
    endif()

    # /Zc:__cplusplus 选项仅在 VS2017 15.7 (MSVC_VERSION >= 1914) 及以上版本支持
    if(MSVC_VERSION GREATER_EQUAL 1914)
        set(MSVC_CXXPLUSPLUS_FLAG "/Zc:__cplusplus")
    endif()

    target_compile_options(ege-common INTERFACE
        /source-charset:utf-8
        /MP
        /D__STDC_LIMIT_MACROS
        /D_USE_MATH_DEFINES
        ${MSVC_CXXPLUSPLUS_FLAG}
        ${CPP_COMPILE_OPTIONS}
        "$<$<CONFIG:DEBUG>:/DDEBUG>"
        "$<$<CONFIG:RELEASE>:/DNDEBUG>"
        "$<$<CONFIG:RELWITHDEBINFO>:/DNDEBUG>"
        "$<$<CONFIG:MINSIZEREL>:/DNDEBUG>"
        "$<IF:$<CONFIG:Debug>,/MDd,/MD>")
    # The prebuilt archive contains ccap; static archives do not carry the
    # source CMake target's Windows Media Foundation link interface.
    target_link_libraries(ege-common INTERFACE mf mfplat mfreadwrite mfuuid shlwapi propsys)
elseif(MINGW AND CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    if(CMAKE_HOST_APPLE)
        message(FATAL_ERROR
            "The macOS MinGW prebuilt package was retired. Build natively with "
            "AppleClang, or use an older EGE release for that workflow.")
    elseif(CMAKE_HOST_UNIX)
        set(osLibDir "mingw-w64-debian")
    else()
        # Note: Automatic detection of MinGW variant (MSYS2/Code::Blocks/RedPanda) is not reliable
        # Default to mingw64 (MSYS2). Users should download the package matching their compiler.
        # Available variants: mingw64 (MSYS2), codeblocks, redpanda (CLion/小熊猫C++)
        # To use a specific variant, use the matching release package
        set(osLibDir "mingw64")
        message(STATUS "Using default MinGW libraries (mingw64). Ensure you downloaded the correct package for your compiler.")
    endif()

    target_compile_options(ege-common INTERFACE -D_FORTIFY_SOURCE=0)
    target_link_options(ege-common INTERFACE -mwindows -static -static-libgcc -static-libstdc++)
    target_link_libraries(ege-common INTERFACE
        graphics gdiplus gdi32 imm32 msimg32 ole32 oleaut32 winmm uuid
        mf mfplat mfreadwrite mfuuid shlwapi propsys)
else()
    message(FATAL_ERROR
        "No prebuilt EGE package is available for ${CMAKE_SYSTEM_NAME} / "
        "${CMAKE_CXX_COMPILER_ID}. Linux requires GCC or Clang with Cairo/X11; macOS "
        "packages require AppleClang.")
endif()

if(DEFINED osLibDir)
    message(STATUS "ege library dir: ${CMAKE_CURRENT_SOURCE_DIR}/lib/${osLibDir}")
    target_link_directories(ege-common INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/lib/${osLibDir})
endif()

file(GLOB DEMO_SRCS
    LIST_DIRECTORIES false
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/demo/*.cpp")

message(STATUS "DEMO_SRCS: ${DEMO_SRCS}")

add_custom_target(demos)

foreach(DEMO_SRC ${DEMO_SRCS})
    message(STATUS "DEMO_SRC: ${DEMO_SRC}")
    get_filename_component(DEMO_NAME ${DEMO_SRC} NAME_WE)

    if(DEMO_NAME STREQUAL "graph_star" AND NOT WIN32)
        message(STATUS "Skipping ${DEMO_NAME}: Windows screensaver demo")
        continue()
    endif()

    add_executable(${DEMO_NAME} ${DEMO_SRC})
    target_link_libraries(${DEMO_NAME} ege-common)
    add_dependencies(demos ${DEMO_NAME})

    if(DEMO_NAME STREQUAL "game_cube_runner")
        target_compile_features(${DEMO_NAME} PRIVATE cxx_std_17)
        if(WIN32)
            # Windows.h's min/max macros break the demo's std::max and
            # std::numeric_limits<T>::max(). Keep this private to the demo.
            target_compile_definitions(${DEMO_NAME} PRIVATE NOMINMAX)
        endif()
    elseif(DEMO_NAME MATCHES "^camera_")
        target_compile_features(${DEMO_NAME} PRIVATE cxx_std_17)
        target_compile_definitions(${DEMO_NAME} PRIVATE
            EGE_ENABLE_CAMERA_CAPTURE=1)
        if(APPLE)
            target_link_options(${DEMO_NAME} PRIVATE
                "-sectcreate" "__TEXT" "__info_plist"
                "${CMAKE_CURRENT_SOURCE_DIR}/demo/macos-camera-info.plist")
        endif()
    endif()
endforeach()

if(WIN32)
    target_sources(graph_rotateimage PRIVATE demo/egelogo.rc)
endif()

# Historical GMP demos are Win32-only and need a compatible static GMP toolchain.
option(EGE_BUILD_LEGACY_GMP_DEMOS "Build optional Win32-only GMP demos with a compatible static GMP toolchain" OFF)
if(WIN32 AND EGE_BUILD_LEGACY_GMP_DEMOS)
    message(STATUS "Finding GMP Library")
    include(CheckCXXSourceCompiles)
    set(CMAKE_REQUIRED_LIBRARIES gmpxx gmp)
    # Verify the same static-link mode as the packaged MinGW demos.
    # A shared-library probe otherwise accepts DLL import libraries which
    # later fail with unresolved __imp___gmpf_* symbols.
    if(MINGW)
        set(CMAKE_REQUIRED_LINK_OPTIONS -static -static-libgcc -static-libstdc++)
    endif()
    check_cxx_source_compiles("
    #include <gmpxx.h>
    int main() {
        mpf_class a(2);
        mpf_class b(3);
        return (a * b > 0) ? 0 : 1;
    }
    " GMP_AVAILABLE)
    unset(CMAKE_REQUIRED_LIBRARIES)
    unset(CMAKE_REQUIRED_LINK_OPTIONS)

    if(GMP_AVAILABLE)
        message(STATUS "Finding GMP Library - found")
        file(
            GLOB GMP_DEMO_SRCS
            LIST_DIRECTORIES false
            CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/demo/gmp-demo/*.cpp"
        )

        foreach(GMP_DEMO_SRC ${GMP_DEMO_SRCS})
            message(STATUS "GMP_DEMO_SRC: ${GMP_DEMO_SRC}")
            get_filename_component(DEMO_NAME ${GMP_DEMO_SRC} NAME_WE)
            add_executable(${DEMO_NAME} ${GMP_DEMO_SRC})
            target_link_libraries(${DEMO_NAME} gmpxx gmp ege-common)
            add_dependencies(demos ${DEMO_NAME})
        endforeach()
    else()
        message(FATAL_ERROR "EGE_BUILD_LEGACY_GMP_DEMOS requires GMP/GMPXX compatible with the selected linker mode.")
    endif()
endif()
