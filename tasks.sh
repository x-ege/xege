#!/usr/bin/env bash

set -e

cd "$(dirname "$0")"
PROJECT_DIR=$(pwd)

# 缓存 WSL 检测结果
__IS_WSL_CACHE=""

function isWsl() {
    if [[ -z "$__IS_WSL_CACHE" ]]; then
        if [[ -f /proc/sys/kernel/osrelease ]] && grep -qi "Microsoft" /proc/sys/kernel/osrelease; then
            __IS_WSL_CACHE=1
        elif [[ -d "/mnt/c/WINDOWS/system32" ]] || command -v wslpath &>/dev/null; then
            __IS_WSL_CACHE=1
        else
            __IS_WSL_CACHE=0
        fi
    fi
    [[ $__IS_WSL_CACHE -eq 1 ]]
}

function isWindows() {
    if ! isWsl; then
        [[ "$OSTYPE" == "msys" || "$OSTYPE" == "cygwin" ]] || [[ -n "$WINDIR" ]]
    else
        [[ "$PROJECT_DIR" =~ ^/mnt/ ]] && [[ -z "$BUILD_EGE_NON_WINDOWS" ]]
    fi
}

function isMacOS() {
    [[ "$(uname -s)" == "Darwin" ]]
}

# macOS 默认构建原生 Mach-O；只有调用方显式指定交叉编译工具链或目标系统时才切换。
# 该判断不受开发机是否安装 mingw-w64 或 Wine 影响。
function isNativeMacOS() {
    isMacOS &&
        ! hasCMakeDefinition "CMAKE_TOOLCHAIN_FILE" &&
        ! cmakeDefinitionEquals "CMAKE_SYSTEM_NAME" "Windows"
}

function isNativeLinux() {
    [[ "$(uname -s)" == "Linux" ]] && ! isWindows &&
        ! hasCMakeDefinition "CMAKE_TOOLCHAIN_FILE" &&
        ! cmakeDefinitionEquals "CMAKE_SYSTEM_NAME" "Windows"
}

function hasCMakeDefinition() {
    local definition="$1"
    local argument
    for argument in "${CMAKE_CONFIG_DEFINE[@]}"; do
        case "$argument" in
        -D"${definition}"=* | -D"${definition}":*=*)
            return 0
            ;;
        esac
    done
    return 1
}

function cmakeDefinitionEquals() {
    local definition="$1"
    local expected_value="$2"
    local argument
    local value
    for argument in "${CMAKE_CONFIG_DEFINE[@]}"; do
        case "$argument" in
        -D"${definition}"=* | -D"${definition}":*=*)
            value="${argument#*=}"
            if [[ "$value" == "$expected_value" ]]; then
                return 0
            fi
            ;;
        esac
    done
    return 1
}

if isWsl && isWindows; then
    # Switch to Git Bash when running in WSL and in a Windows directory
    echo "Detected WSL environment in Windows directory, switching to Git Bash..."
    GIT_BASH_PATH_WIN=$(/mnt/c/Windows/system32/cmd.exe /C "where bash.exe" | grep -i Git | head -n 1 | tr -d '\n\r')
    GIT_BASH_PATH_WSL=$(wslpath -u "$GIT_BASH_PATH_WIN")
    echo "== GIT_BASH_PATH_WIN=$GIT_BASH_PATH_WIN"
    echo "== GIT_BASH_PATH_WSL=$GIT_BASH_PATH_WSL"
    if [[ -f "$GIT_BASH_PATH_WSL" ]]; then
        THIS_BASE_NAME=$(basename "$0")
        "$GIT_BASH_PATH_WSL" "$THIS_BASE_NAME" "$@"
        exit $?
    else
        echo "Git Bash not found, please install Git Bash!" >&2
        exit 1
    fi
fi

# 检测是否为 MSVC 环境的函数
# 判断逻辑：在 Windows 上，除非明确指定了非 MSVC 生成器，否则默认使用 MSVC
function isMSVC() {
    local config_str="${CMAKE_CONFIG_DEFINE[*]}"

    # 如果明确指定了 MinGW/Ninja/Unix Makefiles 生成器，则不是 MSVC
    if [[ "$config_str" == *"MinGW"* ]] || [[ "$config_str" == *"Unix Makefiles"* ]] || [[ "$config_str" == *"Ninja"* ]]; then
        return 1
    fi

    # 检查是否明确指定了 Visual Studio 生成器或工具集
    if [[ "$config_str" == *"Visual Studio"* ]] || [[ "$config_str" == *"-T v1"* ]]; then
        return 0
    fi

    # 检查是否存在 Visual Studio 相关环境变量
    if [[ -n "$VSINSTALLDIR" ]] || [[ -n "$VisualStudioVersion" ]]; then
        return 0
    fi

    # Windows 环境下，如果没有指定生成器，CMake 默认使用 Visual Studio
    if isWindows; then
        return 0
    fi

    return 1
}

# 检测是否明确指定了 MinGW 生成器
function isMinGW() {
    local config_str="${CMAKE_CONFIG_DEFINE[*]}"
    if [[ "$config_str" == *"MinGW"* ]]; then
        return 0
    fi
    return 1
}

# 根据编译器类型和构建类型确定 build 目录
# MSVC: build/ (CMake 自动处理 Debug/Release 子目录)
# MinGW/其他: build/Debug 或 build/Release
function getBuildDir() {
    local base_dir="${EGE_BUILD_ROOT:-$PROJECT_DIR/build}"

    # 如果用户已经通过 --build-dir 指定了目录，使用用户指定的
    if [[ -n "$USER_SPECIFIED_BUILD_DIR" ]]; then
        echo "$USER_SPECIFIED_BUILD_DIR"
        return
    fi

    # MSVC 使用单一 build 目录（CMake 会自动创建 Debug/Release 子目录）
    if isMSVC; then
        echo "$base_dir"
        return
    fi

    # macOS 原生构建不复用历史 MinGW/Windows CMake 缓存；平台目录也便于在
    # VS Code 中识别产物类型。
    if isNativeMacOS; then
        echo "$base_dir/macos/$CMAKE_BUILD_TYPE"
        return
    fi
    if isNativeLinux; then
        echo "$base_dir/linux/$CMAKE_BUILD_TYPE"
        return
    fi

    # MinGW 和其他编译器需要手动区分 Debug/Release 目录
    echo "$base_dir/$CMAKE_BUILD_TYPE"
}

CMAKE_BUILD_DIR=""          # 延迟初始化，在解析完所有参数后设置
USER_SPECIFIED_BUILD_DIR="" # 用户通过 --build-dir 指定的目录

export BUILD_TARGET="" # 默认只构建 xege 静态库

# 默认开Release模式
export CMAKE_BUILD_TYPE="Release"

if [[ -z "$WIN_CMAKE_BUILD_DEFINE" ]]; then
    export WIN_CMAKE_BUILD_DEFINE=""
fi

if [[ -z "$CMAKE_CONFIG_DEFINE" ]]; then
    declare -a CMAKE_CONFIG_DEFINE=(
        "-DCMAKE_POLICY_VERSION_MINIMUM=3.13"
    )
fi

function MY_CMAKE_BUILD_DEFINE() {
    # 使用带引号的数组展开来保持参数中的空格
    local args=("-DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}")
    args+=("${CMAKE_CONFIG_DEFINE[@]}")
    printf '%q ' "${args[@]}"
}

if ! command -v grealpath >/dev/null 2>&1 && command -v realpath >/dev/null 2>&1; then
    function grealpath() {
        realpath $@
    }
fi

function loadCMakeProject() {
    # 构建 cmake 参数数组
    local cmake_args=("-DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}")
    cmake_args+=("${CMAKE_CONFIG_DEFINE[@]}")

    # 始终传入绝对源码路径。构建目录按平台分层，不能再用固定数量的 .. 推导源码位置。
    local source_path="${EGE_SOURCE_PATH:-$PROJECT_DIR}"
    case "$source_path" in
    /* | [A-Za-z]:[\\/]*)
        ;;
    *)
        source_path="$PROJECT_DIR/$source_path"
        ;;
    esac

    # 进入构建目录前解析相对路径；即使 EGE_SOURCE_PATH 是相对仓库的路径，CMake
    # 也必须收到稳定的源码目录。
    if [[ "$source_path" != [A-Za-z]:[\\/]* ]]; then
        if [[ ! -d "$source_path" ]]; then
            echo "Error: EGE source directory does not exist: $source_path" >&2
            return 1
        fi
        source_path="$(cd "$source_path" && pwd -P)"
    fi
    cmake_args+=("$source_path")

    set -x

    mkdir -p "$CMAKE_BUILD_DIR" &&
        cd "$CMAKE_BUILD_DIR" &&
        cmake "${cmake_args[@]}"
    echo "CMake Project Loaded: CMAKE_CONFIG_DEFINE=(${CMAKE_CONFIG_DEFINE[*]})"
    set +x
}

function cmakeCleanAll() {
    if [[ -z "$CMAKE_BUILD_DIR" || "$CMAKE_BUILD_DIR" == "/" ||
          "$CMAKE_BUILD_DIR" == "$PROJECT_DIR" ]]; then
        echo "Error: refusing unsafe build-directory cleanup: $CMAKE_BUILD_DIR" >&2
        return 1
    fi

    # --clean/--reload remove only the selected configuration directory. If a
    # custom non-empty directory is supplied, require proof that it is an EGE
    # CMake tree before deleting it.
    if [[ -d "$CMAKE_BUILD_DIR" && -n "$(ls -A "$CMAKE_BUILD_DIR" 2>/dev/null)" ]]; then
        local cache_file="$CMAKE_BUILD_DIR/CMakeCache.txt"
        local cache_home=""
        local canonical_cache_home=""
        local canonical_project_dir=""
        if [[ -f "$cache_file" ]]; then
            cache_home=$(sed -n \
                's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' "$cache_file" | head -n 1)
        fi
        # CMake may store a physical path or a Windows drive path while Git
        # Bash exposes the checkout through a symlink or /c/... spelling.
        if [[ -n "$cache_home" ]] && command -v cygpath >/dev/null 2>&1; then
            cache_home=$(cygpath -u "$cache_home" 2>/dev/null || printf '%s' "$cache_home")
        fi
        if [[ -n "$cache_home" && -d "$cache_home" ]]; then
            canonical_cache_home=$(cd "$cache_home" && pwd -P)
        fi
        canonical_project_dir=$(cd "$PROJECT_DIR" && pwd -P)
        if [[ -z "$canonical_cache_home" ||
              "$canonical_cache_home" != "$canonical_project_dir" ]]; then
            echo "Error: refusing to remove an unrecognized build directory:" >&2
            echo "  $CMAKE_BUILD_DIR" >&2
            return 1
        fi
    fi

    echo "Removing selected CMake build directory: $CMAKE_BUILD_DIR"
    cmake -E remove_directory "$CMAKE_BUILD_DIR"
}

function reloadCMakeProject() {
    cmakeCleanAll && loadCMakeProject
}

function cmakeBuildAll() {
    pushd "$CMAKE_BUILD_DIR"

    if [[ -n "$BUILD_TARGET" ]]; then
        TARGET_RULE="--target $BUILD_TARGET"
    else
        TARGET_RULE=""
    fi

    set -x

    if compgen -G "*.sln" >/dev/null 2>&1 || compgen -G "*.slnx" >/dev/null 2>&1; then
        # MSVC 专属逻辑
        if [[ -n "$CMAKE_BUILD_TYPE" ]]; then
            export WIN_CMAKE_BUILD_DEFINE="$WIN_CMAKE_BUILD_DEFINE --config $CMAKE_BUILD_TYPE"
        fi

        # ref: https://stackoverflow.com/questions/11865085/out-of-a-git-console-how-do-i-execute-a-batch-file-and-then-return-to-git-conso
        cmd //C "cmake.exe --build . $TARGET_RULE $WIN_CMAKE_BUILD_DEFINE --parallel $(getconf _NPROCESSORS_ONLN)"
    else
        cmake --build . $TARGET_RULE $(test -n "$CMAKE_BUILD_TYPE" && echo --config $CMAKE_BUILD_TYPE) --parallel "$(getconf _NPROCESSORS_ONLN)"
    fi

    set +x
    popd
}

# CTest accepts regular expressions; selectors are literal complete names/labels.
function ctestLiteralPattern() {
    printf '%s' "$1" | sed 's/[][\\.^$*+?(){}|]/\\&/g; s/^/^/; s/$/$/'
}

function renderCTestReport() {
    local python
    for python in python3 python; do
        if command -v "$python" >/dev/null 2>&1 &&
            "$python" -c 'import sys; sys.exit(sys.version_info < (3, 8))' >/dev/null 2>&1; then
            "$python" -B "$PROJECT_DIR/tests/common/ctest_report.py" "$CMAKE_BUILD_DIR/xege-tests.xml" \
                --config "$CMAKE_BUILD_TYPE" --ctest-exit-code "$1" --read-labels
            return $?
        fi
    done
    echo "Warning: HTML report requires Python 3.8+. Kept xege-tests.xml." >&2
}

function runCTest() {
    if [[ ! -f "$CMAKE_BUILD_DIR/CMakeCache.txt" ]]; then
        echo "Error: CMake project is not configured: $CMAKE_BUILD_DIR" >&2
        return 1
    fi
    if [[ "$DO_LIST_TESTS" == false ]]; then
        rm -f "$CMAKE_BUILD_DIR/xege-tests.xml" "$CMAKE_BUILD_DIR/xege-tests.html"
    fi
    # Reconfiguring with tests off can leave a previous CTestTestfile.cmake.
    if grep -Eiq '^EGE_BUILD_TEST:[^=]+=(OFF|NO|FALSE|N|IGNORE|NOTFOUND|0|.*-NOTFOUND)?[[:space:]]*$' "$CMAKE_BUILD_DIR/CMakeCache.txt"; then
        echo "Error: EGE_BUILD_TEST is disabled" >&2
        return 1
    fi
    # A subshell keeps compatibility with CTest 3.13 (no --test-dir).
    (
        cd "$CMAKE_BUILD_DIR"
        local args=(--build-config "$CMAKE_BUILD_TYPE")
        [[ -z "$TEST_MODULE" ]] || args+=(-L "$TEST_MODULE")
        [[ -z "$TEST_CASE" ]] || args+=(-R "$TEST_CASE")
        local help
        help=$(ctest --help)
        local status=0
        if [[ "$DO_LIST_TESTS" == true || "$help" != *--no-tests=* ]]; then
            local listing
            listing=$(ctest "${args[@]}" -N) || status=$?
            if [[ $status -ne 0 || "$DO_LIST_TESTS" == true ]]; then
                printf '%s\n' "$listing"
            fi
            [[ $status -eq 0 ]] || return "$status"
            if ! grep -Eq '^Total Tests: [1-9][0-9]*[[:space:]]*$' <<< "$listing"; then
                echo "Error: no tests selected; check registration and selectors" >&2
                return 1
            fi
        else
            args+=(--no-tests=error)
        fi
        if [[ "$DO_LIST_TESTS" == true ]]; then
            ctest "${args[@]}" --print-labels
            return
        fi

        if [[ "$help" == *--output-junit* ]]; then
            args+=(--output-junit xege-tests.xml)
        fi
        # CTest's own output log preserves live output without a tee pipeline.
        local output
        output=$(mktemp "./xege-ctest.XXXXXX")
        ctest "${args[@]}" --output-on-failure --output-log "$output" || status=$?
        local ctest_status=$status
        if [[ $status -eq 0 ]] && ! grep -Eq '[0-9]+/[0-9]+ Test.* Passed[[:space:]]' "$output"; then
            echo "Error: no selected test completed successfully" >&2
            status=1
        fi
        rm -f "$output"
        if [[ "$help" != *--output-junit* ]]; then
            echo "Warning: XML and HTML reports require CTest 3.21+." >&2
        elif [[ ! -s xege-tests.xml ]]; then
            echo "Error: CTest did not generate xege-tests.xml" >&2
            [[ $status -ne 0 ]] || status=1
        elif ! renderCTestReport "$ctest_status"; then
            [[ $status -ne 0 ]] || status=1
        fi
        return "$status"
    )
}

function printUsage() {
    echo "usage: tasks.sh [--debug|--release] [--load|--reload|--clean] [--build] [--test]"
    echo "                [--list-tests] [--test-module label] [--test-case name]"
    echo "                [--target name] [--run name] [--build-dir path]"
    echo "                [--toolset name] [--arch name] [-G|--generator name]"
    echo "                [--show-config] [--test-release-libs] [-- cmake-options...]"
    echo "                [-h|--help]"
    echo "  --test runs all registered tests. --target only selects what to build."
    echo "  --test-module pixel or --test-case api.pixel runs exact matches."
    echo "  Repeat a selector for alternatives. Combine module and case to narrow the selection."
    echo "  --list-tests shows matching tests and CTest labels without running them."
    echo "  Test runs write xege-tests.xml and xege-tests.html with CTest 3.21+ and Python 3.8+."
    echo "  --clean/--reload remove only the selected CMake build directory."
}

if [[ $# -eq 0 ]]; then
    printUsage
    exit 0
fi

# 定义操作标志
DO_LOAD=false
DO_RELOAD=false
DO_CLEAN=false
DO_BUILD=false
DO_TEST=false
DO_LIST_TESTS=false
TEST_MODULE=""
TEST_CASE=""
DO_SHOW_CONFIG=false
RUN_EXECUTABLE=""

# 第一遍：解析所有参数并设置配置
while [[ $# -gt 0 ]]; do

    PARSE_KEY="$1"

    case "$PARSE_KEY" in
    -h | --help)
        printUsage
        exit 0
        ;;
    --load)
        export DO_LOAD=true
        shift # past argument
        ;;
    --reload)
        export DO_RELOAD=true
        shift # past argument
        ;;
    --clean)
        export DO_CLEAN=true
        shift # past argument
        ;;
    --build)
        export DO_BUILD=true
        shift # past argument
        ;;
    --test)
        export DO_TEST=true
        shift
        ;;
    --list-tests)
        DO_TEST=true
        DO_LIST_TESTS=true
        shift
        ;;
    --test-module | --test-case)
        if [[ $# -lt 2 || -z "$2" || "$2" == -* || "$2" == *$'\n'* || "$2" == *$'\r'* ]]; then
            echo "Error: $PARSE_KEY requires a non-empty selector" >&2
            exit 1
        fi
        DO_TEST=true
        if [[ "$PARSE_KEY" == --test-module ]]; then
            TEST_MODULE="${TEST_MODULE:+$TEST_MODULE|}$(ctestLiteralPattern "$2")"
        else
            TEST_CASE="${TEST_CASE:+$TEST_CASE|}$(ctestLiteralPattern "$2")"
        fi
        shift 2
        ;;
    --show-config)
        export DO_SHOW_CONFIG=true
        shift
        ;;
    --test-release-libs)
        echo "使用 ege 预编译包来编译所有 Demo..."
        export DO_TEST_RELEASE_LIBS=true
        shift # past argument
        ;;
    --build-dir)
        if [[ -z "$2" ]]; then
            echo "Error: --build-dir requires a directory path argument" >&2
            exit 1
        fi
        echo "set build dir to $2"
        if [[ "$2" == /* || "$2" == [A-Za-z]:[\\/]* ]]; then
            export USER_SPECIFIED_BUILD_DIR="$2"
        else
            export USER_SPECIFIED_BUILD_DIR="$PROJECT_DIR/$2"
        fi
        shift
        shift
        ;;
    --debug)
        echo "enable debug mode"
        export CMAKE_BUILD_TYPE="Debug"
        shift
        ;;
    --release)
        echo "enable release mode"
        export CMAKE_BUILD_TYPE="Release"
        shift # past argument
        ;;
    --target)
        if [[ -z "$2" ]]; then
            echo "Error: --target requires a target name argument" >&2
            exit 1
        fi
        echo "set build target to $2"
        export BUILD_TARGET="$2"
        if [[ $BUILD_TARGET == "demos" ]]; then
            CMAKE_CONFIG_DEFINE+=("-DEGE_BUILD_DEMO=ON")
        fi
        shift
        shift
        ;;
    --toolset)
        if [[ -z "$2" ]]; then
            echo "Error: --toolset requires a toolset name argument" >&2
            exit 1
        fi
        echo "set toolset to $2"
        CMAKE_CONFIG_DEFINE+=("-T" "$2")
        shift
        shift
        ;;
    --arch)
        if [[ -z "$2" ]]; then
            echo "Error: --arch requires an architecture argument" >&2
            exit 1
        fi
        echo "set arch to $2"
        CMAKE_CONFIG_DEFINE+=("-A" "$2")
        shift
        shift
        ;;
    -G | --generator)
        if [[ -z "$2" ]]; then
            echo "Error: --generator requires a generator name argument" >&2
            exit 1
        fi
        echo "set generator to $2"
        CMAKE_CONFIG_DEFINE+=("-G" "$2")
        shift
        shift
        ;;
    --)
        shift
        echo "-- 后面的参数全都透传给 CMake"
        if [[ $# -gt 0 ]]; then
            CMAKE_CONFIG_DEFINE+=("$@")
            shift $#
        fi
        break
        ;;
    --run)
        if [[ -z "$2" ]]; then
            echo "Error: --run requires an executable name argument" >&2
            exit 1
        fi
        RUN_EXECUTABLE="$2"
        shift
        shift
        ;;
    *)
        echo "unknown option $PARSE_KEY..."
        exit 1
        ;;
    esac
done

# CMake 的 AUTO 在 macOS 上解析为 CoreGraphics。脚本也显式指定后端，避免本机
# 安装的 MinGW 编译器影响原生构建。
if isNativeMacOS; then
    if ! hasCMakeDefinition "EGE_DEFAULT_BACKEND"; then
        CMAKE_CONFIG_DEFINE+=("-DEGE_DEFAULT_BACKEND=COREGRAPHICS")
    fi
    if ! hasCMakeDefinition "EGE_ENABLE_WINDOW_TESTS"; then
        CMAKE_CONFIG_DEFINE+=("-DEGE_ENABLE_WINDOW_TESTS=OFF")
    fi
    if ! hasCMakeDefinition "CMAKE_OSX_DEPLOYMENT_TARGET"; then
        CMAKE_CONFIG_DEFINE+=("-DCMAKE_OSX_DEPLOYMENT_TARGET:STRING=11.0")
    fi
fi

if isNativeLinux; then
    if ! hasCMakeDefinition "EGE_DEFAULT_BACKEND"; then
        CMAKE_CONFIG_DEFINE+=("-DEGE_DEFAULT_BACKEND=CAIRO")
    fi
    if ! hasCMakeDefinition "EGE_ENABLE_WINDOW_TESTS"; then
        CMAKE_CONFIG_DEFINE+=("-DEGE_ENABLE_WINDOW_TESTS=OFF")
    fi
fi

# 参数解析完成后，初始化 CMAKE_BUILD_DIR
CMAKE_BUILD_DIR="$(getBuildDir)"
export CMAKE_BUILD_DIR
echo "Build directory: $CMAKE_BUILD_DIR (BUILD_TYPE: $CMAKE_BUILD_TYPE)"
if isNativeMacOS; then
    echo "macOS native build: AppleClang/CoreGraphics (headless tests by default)"
elif isNativeLinux; then
    echo "Linux native build: Cairo/Xlib (headless tests by default)"
fi

if [[ "$DO_SHOW_CONFIG" == true ]]; then
    printf 'CMake configure arguments:'
    printf ' %q' "${CMAKE_CONFIG_DEFINE[@]}"
    printf '\n'
fi

# 第二遍：按正确顺序执行操作

if [[ "$DO_CLEAN" == true ]]; then
    echo "DO_CLEAN is true, start cleaning..."
    cmakeCleanAll
fi

if [[ "$DO_RELOAD" == true ]]; then
    echo "DO_RELOAD is true, start reloading CMake project..."
    reloadCMakeProject
fi

if [[ "$DO_LOAD" == true ]]; then
    echo "DO_LOAD is true, start loading CMake project..."
    loadCMakeProject
fi

if [[ "$DO_BUILD" == true ]]; then
    echo "DO_BUILD is true, start building..."
    if [[ ! -f "$CMAKE_BUILD_DIR/CMakeCache.txt" ]]; then
        loadCMakeProject
    fi
    cmakeBuildAll
fi

if [[ "$DO_TEST" == true ]]; then
    echo "DO_TEST is true, start running CTest..."
    runCTest
fi

if [[ "$DO_TEST_RELEASE_LIBS" == true ]]; then
    echo "DO_TEST_RELEASE_LIBS is true, start testing release libs..."

    # 对于测试预编译库的场景，使用独立的 build 目录前缀
    if [[ "$(basename "$CMAKE_BUILD_DIR")" != *"msvc"* ]]; then
        # 非 MSVC 环境，目录名包含构建类型
        _base_name=$(basename "$CMAKE_BUILD_DIR")
        _dir_name=$(dirname "$CMAKE_BUILD_DIR")
        if [[ "$_base_name" == "Debug" || "$_base_name" == "Release" ]]; then
            # 已经是 build/Debug 或 build/Release 格式
            export CMAKE_BUILD_DIR="${_dir_name}-demo/${_base_name}"
        else
            # 旧格式或自定义目录
            if [[ "$CMAKE_BUILD_TYPE" == "Release" ]]; then
                export CMAKE_BUILD_DIR="${CMAKE_BUILD_DIR}-release"
            else
                export CMAKE_BUILD_DIR="${CMAKE_BUILD_DIR}-debug"
            fi
        fi
    fi

    export BUILD_TARGET="demos"
    # 添加预编译库选项
    CMAKE_CONFIG_DEFINE+=("-DEGE_BUILD_DEMO_WITH_PREBUILT_LIBS=ON")
    mkdir -p "$CMAKE_BUILD_DIR" && cd "$CMAKE_BUILD_DIR"
    if [[ ! -f "CMakeCache.txt" ]]; then
        export EGE_SOURCE_PATH="$PROJECT_DIR/demo"
        loadCMakeProject
    fi
    cmakeBuildAll
    echo "Build demo with release libs done."

    if cd "$PROJECT_DIR/Release"; then
        CMAKE_BUILD_DIR_BASE_NAME=$(basename "$CMAKE_BUILD_DIR")
        OUTPUT_BASE_DIR=${CMAKE_BUILD_DIR_BASE_NAME/build-/}
        OUTPUT_DIR="$PROJECT_DIR/Release/bin/$OUTPUT_BASE_DIR"
        mkdir -p "$OUTPUT_DIR"
        echo "Copying executables to $OUTPUT_DIR"
        cd "$CMAKE_BUILD_DIR"
        if isNativeMacOS || isNativeLinux; then
            # Native package demos are extensionless executables. Exclude
            # CMake probes and metadata.
            find . -maxdepth 2 -type f -perm -111 -print0 |
                while IFS= read -r -d '' file; do
                    [[ "$file" == */CMakeFiles/* ]] && continue
                    if isNativeMacOS; then
                        file "$file" | grep -q "Mach-O.*executable" || continue
                    else
                        file "$file" | grep -q "ELF.*executable" || continue
                    fi
                    relative_path="${file#./}"
                    mkdir -p "$OUTPUT_DIR/$(dirname "$relative_path")"
                    cp "$file" "$OUTPUT_DIR/$relative_path"
                done
        else
            # Preserve the relative layout of Windows demo executables.
            find . -maxdepth 2 -type f -name "*.exe" -print0 |
                while IFS= read -r -d '' file; do
                    relative_path="${file#./}"
                    mkdir -p "$OUTPUT_DIR/$(dirname "$relative_path")"
                    cp "$file" "$OUTPUT_DIR/$relative_path"
                done
        fi
    else
        echo "Release directory does not exist, skipping copy."
    fi
fi

if [[ -n "$RUN_EXECUTABLE" ]]; then
    # 根据编译器类型确定可执行文件路径
    exe_path=""
    if isMSVC; then
        # MSVC: demo/<BuildType>/xxx.exe
        [[ "$RUN_EXECUTABLE" == *.exe ]] || RUN_EXECUTABLE="${RUN_EXECUTABLE}.exe"
        exe_path="$CMAKE_BUILD_DIR/demo/$CMAKE_BUILD_TYPE/$RUN_EXECUTABLE"
    else
        if isNativeMacOS || isNativeLinux; then
            # Native CMake targets are extensionless executables.
            RUN_EXECUTABLE="${RUN_EXECUTABLE%.exe}"
        elif [[ "$RUN_EXECUTABLE" != *.exe ]] && ! isWindows; then
            # 非原生 Unix 调用沿用历史行为，交叉编译 Windows 目标。
            RUN_EXECUTABLE="${RUN_EXECUTABLE}.exe"
        fi
        exe_path="$CMAKE_BUILD_DIR/demo/$RUN_EXECUTABLE"
    fi

    if isWindows || isNativeMacOS || isNativeLinux; then
        echo "run $exe_path"
        "$exe_path"
    else
        echo run "$exe_path"
        if command -v wine64 &>/dev/null; then
            wine64 "$exe_path"
        elif command -v wine &>/dev/null; then
            wine "$exe_path"
        else
            echo "Command 'wine64' not found, please install wine first."
        fi
    fi
fi
