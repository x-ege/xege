cmake_minimum_required(VERSION 3.13)

if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    set(EGE_IS_ROOT_PROJECT ON)
else()
    set(EGE_IS_ROOT_PROJECT OFF)
endif()

if(NOT DEFINED CMAKE_POLICY_VERSION_MINIMUM)
    set(CMAKE_POLICY_VERSION_MINIMUM 3.13)
endif()
cmake_policy(VERSION ${CMAKE_POLICY_VERSION_MINIMUM})

# 原生 Apple 构建兼容项目支持的最低 macOS 版本。该配置必须位于
# project()/enable_language() 之前，否则对象文件会继承滚动更新的构建机 SDK 版本。
# 调用方显式设置的值优先，交叉编译工具链不受影响。
if(CMAKE_HOST_APPLE
        AND NOT CMAKE_TOOLCHAIN_FILE
        AND (NOT DEFINED CMAKE_SYSTEM_NAME OR CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        AND NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING
        "Minimum macOS version supported by native XEGE builds")
endif()

# 交叉编译器必须通过 toolchain 文件在 project() 前选择。Unix 宿主机不再隐式代表
# Windows 目标，实际目标平台始终以 CMAKE_SYSTEM_NAME 为准。
project(XEGE LANGUAGES C CXX)

option(EGE_CLEAR_OPTIONS_CACHE "Clear XEGE option caches before configuring" OFF)
if(EGE_CLEAR_OPTIONS_CACHE AND EGE_IS_ROOT_PROJECT)
    foreach(_ege_cached_option
            EGE_BUILD_DEMO
            EGE_BUILD_TEST
            EGE_ENABLE_WINDOW_TESTS
            EGE_ENABLE_CAMERA_TESTS
            EGE_BUILD_TEMP
            EGE_DEFAULT_BACKEND
            EGE_ENABLE_CAMERA_CAPTURE
            EGE_ENABLE_CPP17
            EGE_DISABLE_DEBUG_INFO)
        unset(${_ege_cached_option} CACHE)
    endforeach()
    # 缓存清理只执行一次，避免后续每次配置都再次重置。
    set(EGE_CLEAR_OPTIONS_CACHE OFF CACHE BOOL
        "Clear XEGE option caches before configuring" FORCE)
endif()

option(EGE_BUILD_DEMO "Build EGE demos" ${EGE_IS_ROOT_PROJECT})
option(EGE_BUILD_TEST "Build EGE tests" ${EGE_IS_ROOT_PROJECT})
option(EGE_ENABLE_WINDOW_TESTS
    "Register tests that create visible native windows (never enabled by default)" OFF)
option(EGE_ENABLE_CAMERA_TESTS
    "Register tests that exercise a virtual native camera (never enabled by default)" OFF)
option(EGE_BUILD_TEMP "Build EGE temporary programs" ${EGE_IS_ROOT_PROJECT})

# EGE_DISABLE_DEBUG_INFO：优先使用 CMake 参数，其次检查环境变量，默认关闭。
if(NOT DEFINED EGE_DISABLE_DEBUG_INFO)
    if(DEFINED ENV{EGE_DISABLE_DEBUG_INFO}
            AND "$ENV{EGE_DISABLE_DEBUG_INFO}" MATCHES
                "^(1|[Tt][Rr][Uu][Ee]|[Oo][Nn]|[Yy][Ee][Ss])$")
        set(_ege_disable_debug_info_default ON)
    else()
        set(_ege_disable_debug_info_default OFF)
    endif()
    set(EGE_DISABLE_DEBUG_INFO ${_ege_disable_debug_info_default} CACHE BOOL
        "Disable debug information to avoid MSVC LNK4099 warnings")
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(EgeBackends)
include(EgeSources)

# 单配置生成器默认使用 Release；多配置生成器保持 CMAKE_BUILD_TYPE 为空。
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        Debug Release RelWithDebInfo MinSizeRel)
endif()

# 检查并启用 ccache；它只影响编译缓存，不参与目标平台判断。
if(EGE_IS_ROOT_PROJECT AND NOT CMAKE_GENERATOR MATCHES "Visual Studio")
    find_program(EGE_CCACHE_PROGRAM ccache)
    if(EGE_CCACHE_PROGRAM)
        execute_process(
            COMMAND "${EGE_CCACHE_PROGRAM}" --version
            RESULT_VARIABLE _ege_ccache_result
            OUTPUT_QUIET
            ERROR_QUIET
        )
        if(_ege_ccache_result EQUAL 0)
            set(CMAKE_C_COMPILER_LAUNCHER "${EGE_CCACHE_PROGRAM}")
            set(CMAKE_CXX_COMPILER_LAUNCHER "${EGE_CCACHE_PROGRAM}")
        else()
            message(WARNING
                "ccache was found at ${EGE_CCACHE_PROGRAM}, but it cannot run; "
                "building without a compiler launcher")
            unset(CMAKE_C_COMPILER_LAUNCHER)
            unset(CMAKE_CXX_COMPILER_LAUNCHER)
        endif()
    endif()
endif()

if(DEFINED EGE_ENABLE_CPP17 AND NOT EGE_ENABLE_CPP17)
    message(WARNING "XEGE requires C++17. EGE_ENABLE_CPP17=OFF is ignored.")
endif()

# CMake 配置阶段不修改源码目录，也不访问网络。完整递归克隆默认启用相机；缺少
# ccap 时仍允许配置，并提示明确的恢复命令。
set(_ege_ccap_ready OFF)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/ccap/include/ccap.h"
        AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/ccap/src/ccap_core.cpp")
    set(_ege_ccap_ready ON)
endif()

option(EGE_ENABLE_CAMERA_CAPTURE "Enable camera capture" ${_ege_ccap_ready})

if(EGE_ENABLE_CAMERA_CAPTURE AND NOT _ege_ccap_ready)
    message(FATAL_ERROR
        "EGE_ENABLE_CAMERA_CAPTURE=ON requires the ccap submodule. "
        "Run 'git submodule update --init --recursive 3rdparty/ccap' before "
        "configuring; CMake will not update submodules automatically.")
elseif(NOT _ege_ccap_ready)
    message(STATUS
        "ccap submodule is absent; camera capture is disabled. Run "
        "'git submodule update --init --recursive 3rdparty/ccap' to enable it.")
endif()

add_library(xege STATIC ${EGE_FRONTEND_SOURCES})
target_include_directories(xege
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# 只要求库源码使用 C++17，调用方保留自己的语言标准。
target_compile_features(xege PRIVATE cxx_std_17)
set_target_properties(xege PROPERTIES CXX_EXTENSIONS OFF)
target_compile_definitions(xege PRIVATE EGE_ENABLE_CPP17=1)

if(EGE_ENABLE_CAMERA_CAPTURE)
    include(CheckCXXCompilerFlag)
    # 检查编译器是否支持 AVX2。
    if(MSVC)
        check_cxx_compiler_flag("/arch:AVX2" CCAP_SUPPORTS_AVX2)
    else()
        check_cxx_compiler_flag("-mavx2" CCAP_SUPPORTS_AVX2)
    endif()

    target_include_directories(xege PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/ccap/include")
    target_sources(xege PRIVATE ${EGE_CCAP_SOURCES})
    target_compile_definitions(xege PRIVATE EGE_ENABLE_CAMERA_CAPTURE=1)

    set(_ege_ccap_avx2_source
        "${CMAKE_CURRENT_SOURCE_DIR}/3rdparty/ccap/src/ccap_convert_avx2.cpp")
    if(CCAP_SUPPORTS_AVX2)
        if(MSVC)
            set_source_files_properties(${_ege_ccap_avx2_source}
                PROPERTIES COMPILE_OPTIONS "/arch:AVX2")
        else()
            set_source_files_properties(${_ege_ccap_avx2_source}
                PROPERTIES COMPILE_OPTIONS "-mavx2;-mfma")
        endif()
    else()
        target_compile_definitions(xege PRIVATE ENABLE_AVX2_IMP=0)
    endif()

    if(APPLE)
        enable_language(OBJCXX)
        target_sources(xege PRIVATE ${EGE_CCAP_APPLE_SOURCES})
        set_source_files_properties(${EGE_CCAP_APPLE_SOURCES}
            PROPERTIES COMPILE_OPTIONS "-fobjc-arc")
        _ege_find_required_framework(EGE_FOUNDATION_FRAMEWORK Foundation)
        _ege_find_required_framework(EGE_AVFOUNDATION_FRAMEWORK AVFoundation)
        _ege_find_required_framework(EGE_COREVIDEO_FRAMEWORK CoreVideo)
        _ege_find_required_framework(EGE_COREMEDIA_FRAMEWORK CoreMedia)
        _ege_find_required_framework(EGE_ACCELERATE_FRAMEWORK Accelerate)
        target_link_libraries(xege PRIVATE
            "${EGE_FOUNDATION_FRAMEWORK}"
            "${EGE_AVFOUNDATION_FRAMEWORK}"
            "${EGE_COREVIDEO_FRAMEWORK}"
            "${EGE_COREMEDIA_FRAMEWORK}"
            "${EGE_ACCELERATE_FRAMEWORK}"
        )
        target_compile_definitions(xege PRIVATE
            CCAP_ENABLE_FILE_PLAYBACK=1
            CCAP_ENABLE_VIDEO_WRITER=1)
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        find_package(Threads REQUIRED)
        target_link_libraries(xege PRIVATE Threads::Threads)
    elseif(WIN32)
        target_sources(xege PRIVATE ${EGE_CCAP_WINDOWS_SOURCES})
        if(MINGW)
            # mingw-w64 9.x 的 mfidl.h 缺少 MFCreateDeviceSource 声明（10.0.0 起才补齐），
            # 但 mf.lib 一直导出该符号。编译器/运行时头文件补丁统一放在
            # src/compiler_compat/<toolchain>/，这里只强制包含到实际用到它的 ccap MSMF 源文件。
            set_source_files_properties(
                "3rdparty/ccap/src/ccap_imp_windows_msmf.cpp"
                PROPERTIES COMPILE_OPTIONS
                "-include;${CMAKE_CURRENT_SOURCE_DIR}/src/compiler_compat/mingw-w64/mfidl_compat.h")
        endif()
        target_link_libraries(xege PRIVATE
            mf mfplat mfreadwrite mfuuid shlwapi propsys)
        target_compile_definitions(xege PRIVATE
            CCAP_ENABLE_FILE_PLAYBACK=1
            CCAP_ENABLE_VIDEO_WRITER=1)
    endif()
endif()

if(APPLE)
    # 父工程显式指定的 Objective-C++ 标准会覆盖从 C++ 目标继承的标准。
    if(CMAKE_OBJCXX_STANDARD MATCHES "^(98|11|14)$")
        set_target_properties(xege PROPERTIES OBJCXX_STANDARD 17 OBJCXX_STANDARD_REQUIRED ON)
    endif()
    set(_ege_macos_music_source
        "${CMAKE_CURRENT_SOURCE_DIR}/${EGE_APPLE_MUSIC_SOURCES}")
    if(NOT EXISTS "${_ege_macos_music_source}")
        message(FATAL_ERROR
            "The macOS MUSIC backend is missing: ${_ege_macos_music_source}")
    endif()
    enable_language(OBJCXX)
    target_sources(xege PRIVATE "${_ege_macos_music_source}")
    set_source_files_properties("${_ege_macos_music_source}"
        PROPERTIES COMPILE_OPTIONS "-fobjc-arc")
    _ege_find_required_framework(EGE_FOUNDATION_FRAMEWORK Foundation)
    _ege_find_required_framework(EGE_AVFAUDIO_FRAMEWORK AVFAudio)
    _ege_find_required_framework(EGE_AUDIOTOOLBOX_FRAMEWORK AudioToolbox)
    target_link_libraries(xege PRIVATE
        "${EGE_FOUNDATION_FRAMEWORK}"
        "${EGE_AVFAUDIO_FRAMEWORK}"
        "${EGE_AUDIOTOOLBOX_FRAMEWORK}")
endif()

ege_configure_backend(xege)

# 设置库文件名：MSVC Debug 使用 graphicsd，其余配置统一使用 graphics。
if(MSVC)
    set_target_properties(xege PROPERTIES
        OUTPUT_NAME_DEBUG graphicsd
        OUTPUT_NAME_RELEASE graphics
        OUTPUT_NAME_RELWITHDEBINFO graphics
        OUTPUT_NAME_MINSIZEREL graphics
    )
else()
    set_target_properties(xege PROPERTIES OUTPUT_NAME graphics)
endif()

target_compile_definitions(xege
    PUBLIC
        $<$<CONFIG:Debug>:DEBUG=1>
        $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
    PRIVATE
        EGE_GRAPH_LIB_BUILD=1
)

if(MSVC)
    # 禁用调试信息时移除对象文件中的 PDB 路径，避免使用者链接时出现 LNK4099。
    if(EGE_DISABLE_DEBUG_INFO)
        foreach(_config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
            foreach(_language C CXX)
                string(REPLACE "/Zi" ""
                    CMAKE_${_language}_FLAGS_${_config}
                    "${CMAKE_${_language}_FLAGS_${_config}}")
                string(REPLACE "/ZI" ""
                    CMAKE_${_language}_FLAGS_${_config}
                    "${CMAKE_${_language}_FLAGS_${_config}}")
            endforeach()
        endforeach()
    endif()

    # MSVC 2015 及以上支持 /utf-8，旧版本由发布脚本处理源码编码。
    if(MSVC_VERSION GREATER_EQUAL 1900)
        target_compile_options(xege PRIVATE /utf-8 /MP /Zl)
    else()
        target_compile_options(xege PRIVATE /MP /Zl)
    endif()
    target_compile_options(xege PUBLIC
        /DNOMINMAX=1
        /D_CRT_SECURE_NO_WARNINGS=1
        /Zc:__cplusplus
    )
    # 以下兼容选项仅在 EGE 内部生效；对外发布仍保障运行库与内存分配匹配。
    target_compile_definitions(xege PRIVATE
        _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH=1
        _ALLOW_RUNTIME_LIBRARY_MISMATCH=1
        _CRT_NON_CONFORMING_SWPRINTFS=1
        _CRT_SECURE_NO_WARNINGS=1
        _CRT_SECURE_NO_DEPRECATE=1
    )
    if(MSVC_VERSION EQUAL 1200)
        # VC6 默认使用 /ML(d)，这里覆盖 CMake 的运行库选择；D4025 警告可忽略。
        target_compile_options(xege PRIVATE
            $<$<CONFIG:Debug>:/MLd>
            $<$<CONFIG:Release>:/ML>)
    endif()
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND DEFINED EGE_CRT_COMPAT_DEVCPP)
        target_compile_definitions(xege PRIVATE
            _GLIBCXX_USE_CXX11_ABI=0
            EGE_CRT_COMPAT_DEVCPP=1)
    endif()
    if(UNIX OR MINGW)
        target_compile_definitions(xege PRIVATE _FORTIFY_SOURCE=0)
    endif()
else()
    message(FATAL_ERROR "Unsupported compiler: ${CMAKE_CXX_COMPILER_ID}")
endif()

# Windows 发布构建按函数组织静态库，并在最终可执行文件中移除未引用段。原生后端
# 增加的跨平台 API 不应迫使只使用 GDI 的程序携带未调用实现。
#if(WIN32)
#    if(MSVC)
#        target_compile_options(xege PRIVATE
#            $<$<CONFIG:Release>:/Gy>
#            $<$<CONFIG:RelWithDebInfo>:/Gy>
#            $<$<CONFIG:MinSizeRel>:/Gy>)
#        target_link_options(xege INTERFACE
#            $<$<CONFIG:Release>:/OPT:REF>
#            $<$<CONFIG:RelWithDebInfo>:/OPT:REF>
#            $<$<CONFIG:MinSizeRel>:/OPT:REF>)
#    elseif(MINGW AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
#        target_compile_options(xege PRIVATE
#            $<$<CONFIG:Release>:-ffunction-sections>
#            $<$<CONFIG:RelWithDebInfo>:-ffunction-sections>
#            $<$<CONFIG:MinSizeRel>:-ffunction-sections>)
#        target_link_options(xege INTERFACE
#            $<$<CONFIG:Release>:-Wl,--gc-sections>
#            $<$<CONFIG:RelWithDebInfo>:-Wl,--gc-sections>
#            $<$<CONFIG:MinSizeRel>:-Wl,--gc-sections>)
#    endif()
#endif() # 目前实测不会在可执行文件产生效果，仅会大幅增加静态库体积

# macOS 静态库包含完整的可移植增强绘图实现。发布构建让最终可执行文件移除
# 未引用的函数，避免仅使用基础 API 的程序携带整个 fallback 对象。
if(APPLE)
    target_link_options(xege INTERFACE
        $<$<CONFIG:Release>:-Wl,-dead_strip>
        $<$<CONFIG:RelWithDebInfo>:-Wl,-dead_strip>
        $<$<CONFIG:MinSizeRel>:-Wl,-dead_strip>)
endif()

# enable_testing() 具有目录作用域，必须在此调用，子目录注册的测试才能从顶层看到。
if(EGE_BUILD_TEST)
    enable_testing()
    add_executable(ege_random_contract tests/random_contract_test.cpp)
    target_compile_features(ege_random_contract PRIVATE cxx_std_11)
    target_compile_definitions(ege_random_contract PRIVATE EGE_GRAPH_NO_LIB SHOW_CONSOLE=1 NOMINMAX)
    target_link_libraries(ege_random_contract PRIVATE xege)
    add_test(NAME public.random_contract COMMAND ege_random_contract)
    add_executable(ege_wide_format_contract tests/wide_format_contract_test.cpp)
    target_compile_features(ege_wide_format_contract PRIVATE cxx_std_11)
    target_compile_definitions(ege_wide_format_contract PRIVATE EGE_GRAPH_NO_LIB SHOW_CONSOLE=1 NOMINMAX)
    if(MSVC)
        target_compile_options(ege_wide_format_contract PRIVATE /utf-8)
    endif()
    target_link_libraries(ege_wide_format_contract PRIVATE xege)
    add_test(NAME public.wide_format_contract COMMAND ege_wide_format_contract)
    # 历史 putimage 测试直接链接 Win32 库，只用于 GDI 回归；原生平台测试放在
    # tests/native，不携带 Windows 链接依赖。
    if(WIN32 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
        add_subdirectory(tests)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/native/CMakeLists.txt")
        add_subdirectory(tests/native)
    endif()
    if(EGE_IS_ROOT_PROJECT)
        if(CMAKE_GENERATOR STREQUAL "Xcode")
            # Xcode's OBJECT_FILE_DIR_normal is derived from the target name
            # (`xege.build`), not the CMake project name (`XEGE.build`). These
            # differ on case-sensitive macOS volumes.
            set(_ege_native_object_dir
                "${CMAKE_CURRENT_BINARY_DIR}/build/xege.build/$<CONFIG>/Objects-normal")
        else()
            set(_ege_native_object_dir
                "${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/xege.dir")
        endif()
        add_test(NAME cmake.backend_default_contract
            COMMAND "${CMAKE_COMMAND}"
                -DEGE_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
                -DEGE_CONTRACT_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}/tests/cmake/backend-default
                -DEGE_EXPECTED_BACKEND=${EGE_RESOLVED_BACKEND}
                -DEGE_GENERATOR=${CMAKE_GENERATOR}
                -DEGE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
                -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cmake/backend_contract.cmake)
        # Exercise the outer target, including Win32 on a 64-bit host. Ninja
        # and the compiler may have been selected by path instead of PATH.
        set(_ege_standard_args -G "${CMAKE_GENERATOR}")
        if(CMAKE_GENERATOR_PLATFORM)
            list(APPEND _ege_standard_args -A "${CMAKE_GENERATOR_PLATFORM}")
        endif()
        if(CMAKE_GENERATOR_TOOLSET)
            list(APPEND _ege_standard_args -T "${CMAKE_GENERATOR_TOOLSET}")
        endif()
        if(CMAKE_GENERATOR MATCHES "Ninja|Makefiles")
            list(APPEND _ege_standard_args
                "-DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}"
                "-DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}"
                "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}")
        endif()
        add_test(NAME cmake.source_standard
            COMMAND "${CMAKE_COMMAND}" ${_ege_standard_args}
                -S "${CMAKE_CURRENT_SOURCE_DIR}/tests/cmake/source_standard"
                -B "${CMAKE_CURRENT_BINARY_DIR}/tests/cmake/source-standard"
                "-DEGE_EXPECTED_POINTER_SIZE=${CMAKE_SIZEOF_VOID_P}"
                "-DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}")
        add_test(NAME cmake.mingw_toolchain_contract
            COMMAND "${CMAKE_COMMAND}"
                -DEGE_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
                -DEGE_TOOLCHAIN_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}/tests/cmake/mingw-toolchain
                -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cmake/mingw_toolchain_contract.cmake)
        add_test(NAME cmake.macos_release_contract
            COMMAND "${CMAKE_COMMAND}"
                -DEGE_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
                -DEGE_NATIVE_LIBRARY=$<TARGET_FILE:xege>
                -DEGE_NATIVE_OBJECT_DIR=${_ege_native_object_dir}
                -DEGE_TARGET_APPLE=${APPLE}
                -DEGE_EXPECTED_MACOS_DEPLOYMENT_TARGET=${CMAKE_OSX_DEPLOYMENT_TARGET}
                -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cmake/macos_release_contract.cmake)
        if(APPLE)
            add_test(NAME cmake.macos_native_tasks_contract
                COMMAND "${CMAKE_COMMAND}"
                    -DEGE_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
                    -DEGE_TASKS_CONTRACT_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}/tests/cmake/tasks-native-probe
                    -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cmake/macos_native_tasks_contract.cmake)
        endif()
    endif()
endif()

if(EGE_BUILD_DEMO)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/demo/CMakeLists.txt")
        add_subdirectory(demo)
    else()
        message(STATUS "EGE demo sources are absent; skipping demos")
    endif()
endif()

if(EGE_BUILD_TEMP)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/temp/CMakeLists.txt")
        add_subdirectory(temp)
    else()
        message(STATUS "EGE temporary sources are absent; skipping")
    endif()
endif()

message(STATUS "XEGE configuration")
message(STATUS "  Target platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  Default backend: ${EGE_RESOLVED_BACKEND}")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
if(APPLE)
    message(STATUS "  macOS deployment target: ${CMAKE_OSX_DEPLOYMENT_TARGET}")
endif()
if(CMAKE_CONFIGURATION_TYPES)
    message(STATUS "  Build configurations: ${CMAKE_CONFIGURATION_TYPES}")
else()
    message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
endif()
