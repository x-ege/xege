#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/.."
EGE_DIR=$(pwd -P)
RELEASE_DIR="${EGE_RELEASE_DIR:-$EGE_DIR/Release}"
BUILD_ROOT="${EGE_RELEASE_BUILD_ROOT:-$EGE_DIR/build/release-local}"
MACOS_DEPLOYMENT_TARGET="${EGE_MACOS_DEPLOYMENT_TARGET:-11.0}"
LINUX_ARCH="$(uname -m)"
# Native (default) or explicit Windows cross-compile on a Linux host.
LINUX_TARGET="${EGE_LINUX_RELEASE_TARGET:-native}"
if [[ "$LINUX_TARGET" != "native" && "$LINUX_TARGET" != "windows-cross" ]]; then
    echo "EGE_LINUX_RELEASE_TARGET must be native or windows-cross" >&2
    exit 1
fi

prepare_package_smoke() {
    local smoke_source="$BUILD_ROOT/package-smoke-source"
    local smoke_build="$BUILD_ROOT/package-smoke-build"

    cmake -E remove_directory "$smoke_source"
    cmake -E remove_directory "$smoke_build"
    cmake -E make_directory "$smoke_source/lib"
    cp -R "$EGE_DIR/include" "$EGE_DIR/demo" "$smoke_source/"
    cp "$EGE_DIR/.github/release-assets/CMakeLists.txt" "$smoke_source/"
    mkdir -p "$smoke_source/cmake" "$smoke_source/tests"
    cp "$EGE_DIR/tests/random_contract_test.cpp" "$smoke_source/tests/"
    cp "$EGE_DIR/cmake/EgePrebuiltToolchain.cmake" "$smoke_source/cmake/"

    if [[ $(uname -s) == "Darwin" ]]; then
        cmake -E make_directory "$smoke_source/lib/macOS"
        cp "$RELEASE_DIR/lib/macOS/libgraphics.a" \
            "$smoke_source/lib/macOS/"
        cmake -S "$smoke_source" -B "$smoke_build" \
            -DCMAKE_BUILD_TYPE=Release -DEGE_BUILD_PACKAGE_TESTS=ON \
            -DCMAKE_OSX_DEPLOYMENT_TARGET="$MACOS_DEPLOYMENT_TARGET"
    elif [[ "$LINUX_TARGET" == "native" ]]; then
        cmake -E make_directory "$smoke_source/lib/linux/$LINUX_ARCH"
        cp "$RELEASE_DIR/lib/linux/$LINUX_ARCH/libgraphics.a" \
            "$smoke_source/lib/linux/$LINUX_ARCH/"
        cmake -S "$smoke_source" -B "$smoke_build" \
            -DCMAKE_BUILD_TYPE=Release -DEGE_BUILD_PACKAGE_TESTS=ON
    else
        cmake -E make_directory "$smoke_source/lib/mingw-w64-debian"
        cp "$RELEASE_DIR/lib/mingw-w64-debian/"* \
            "$smoke_source/lib/mingw-w64-debian/"
        cmake -S "$smoke_source" -B "$smoke_build" \
            -DCMAKE_BUILD_TYPE=Release \
            -DCMAKE_TOOLCHAIN_FILE="$EGE_DIR/cmake/toolchains/mingw-w64.cmake"
    fi
    cmake --build "$smoke_build" --target demos --parallel 3
    if [[ $(uname -s) == "Darwin" || "$LINUX_TARGET" == "native" ]]; then
        cmake --build "$smoke_build" --target ege_sdk_random_contract --parallel 3
        ctest --test-dir "$smoke_build" -R '^public.random_contract$' --output-on-failure
    fi

    if [[ $(uname -s) == "Linux" && "$LINUX_TARGET" == "native" ]]; then
        # Prove that the external consumer is ELF (not PE), with the native
        # graphics/X11 libraries and no Windows runtime dependency.
        file "$smoke_build/graph_5star" | grep -q "ELF 64-bit"
        LC_ALL=C readelf -h "$smoke_build/graph_5star" | grep -q "Advanced Micro Devices X86-64"
        dependencies="$(ldd "$smoke_build/graph_5star")"
        printf '%s\n' "$dependencies"
        grep -q "libcairo.so" <<<"$dependencies"
        grep -q "libX11.so" <<<"$dependencies"
        if grep -Eiq 'not found|lib(Qt|gtk|gdk|wx|SDL|glfw|webkit|electron|pango)|wine' <<<"$dependencies"; then
            echo "Unexpected or unresolved GUI dependency" >&2
            exit 1
        fi
    elif [[ $(uname -s) == "Darwin" ]]; then
        for arch in arm64 x86_64; do
            local arch_smoke_build="$BUILD_ROOT/package-smoke-$arch"
            cmake -E remove_directory "$arch_smoke_build"
            cmake -S "$smoke_source" -B "$arch_smoke_build" \
                -DCMAKE_BUILD_TYPE=Release \
                -DCMAKE_OSX_ARCHITECTURES="$arch" \
                -DEGE_BUILD_PACKAGE_TESTS=ON \
                -DCMAKE_OSX_DEPLOYMENT_TARGET="$MACOS_DEPLOYMENT_TARGET"
            cmake --build "$arch_smoke_build" \
                --target graph_5star camera_base ege_sdk_random_contract --parallel 3
            xcrun lipo "$arch_smoke_build/graph_5star" \
                -verify_arch "$arch"
            xcrun lipo "$arch_smoke_build/camera_base" \
                -verify_arch "$arch"
            xcrun lipo "$arch_smoke_build/ege_sdk_random_contract" -verify_arch "$arch"
            if [[ $(uname -m) == "$arch" ]]; then
                ctest --test-dir "$arch_smoke_build" -R '^public.random_contract$' --output-on-failure
            fi
        done
    fi
}

if [[ $(uname -s) == "Darwin" ]]; then
    for arch in arm64 x86_64; do
        arch_build="$BUILD_ROOT/macos-$arch"
        cmake -S "$EGE_DIR" -B "$arch_build" \
            -DCMAKE_BUILD_TYPE=Release \
            -DCMAKE_OSX_ARCHITECTURES="$arch" \
            -DCMAKE_OSX_DEPLOYMENT_TARGET="$MACOS_DEPLOYMENT_TARGET" \
            -DEGE_DEFAULT_BACKEND=COREGRAPHICS \
            -DEGE_ENABLE_CAMERA_CAPTURE=ON \
            -DEGE_BUILD_TEST=OFF \
            -DEGE_BUILD_DEMO=OFF \
            -DEGE_BUILD_TEMP=OFF
        cmake --build "$arch_build" --target xege --parallel 3

        minos_values=$(find "$arch_build/CMakeFiles/xege.dir" \
            -name '*.o' -print0 | while IFS= read -r -d '' object; do
                xcrun vtool -show-build "$object"
            done | awk '$1 == "minos" { print $2 }' | sort -u)
        if [[ "$minos_values" != "$MACOS_DEPLOYMENT_TARGET" ]]; then
            echo "Unexpected ${arch} deployment target: ${minos_values}" >&2
            exit 1
        fi
    done

    cmake -E make_directory "$RELEASE_DIR/lib/macOS"
    xcrun lipo -create \
        "$BUILD_ROOT/macos-arm64/libgraphics.a" \
        "$BUILD_ROOT/macos-x86_64/libgraphics.a" \
        -output "$RELEASE_DIR/lib/macOS/libgraphics.a"
    xcrun lipo "$RELEASE_DIR/lib/macOS/libgraphics.a" \
        -verify_arch arm64 x86_64
    prepare_package_smoke
    echo "Created and verified universal macOS library: $RELEASE_DIR/lib/macOS/libgraphics.a"
elif [[ $(uname -s) == "Linux" && "$LINUX_TARGET" == "native" ]]; then
    if [[ "$LINUX_ARCH" != "x86_64" ]]; then
        echo "Only the native Linux x86_64 release archive is currently supported; build from source on $LINUX_ARCH." >&2
        exit 1
    fi
    linux_build="$BUILD_ROOT/linux-native-$LINUX_ARCH"
    cmake -S "$EGE_DIR" -B "$linux_build" \
        -DCMAKE_BUILD_TYPE=Release \
        -DEGE_DEFAULT_BACKEND=CAIRO \
        -DEGE_ENABLE_CAMERA_CAPTURE=ON \
        -DEGE_BUILD_TEST=OFF \
        -DEGE_BUILD_DEMO=OFF \
        -DEGE_BUILD_TEMP=OFF
    cmake --build "$linux_build" --target xege --parallel 3
    cmake -E make_directory "$RELEASE_DIR/lib/linux/$LINUX_ARCH"
    cp "$linux_build/libgraphics.a" "$RELEASE_DIR/lib/linux/$LINUX_ARCH/"
    prepare_package_smoke
    echo "Created and verified native Linux library: $RELEASE_DIR/lib/linux/$LINUX_ARCH/libgraphics.a"
elif [[ $(uname -s) == "Linux" ]]; then
    linux_build="$BUILD_ROOT/mingw-w64-debian"
    cmake -S "$EGE_DIR" -B "$linux_build" \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_TOOLCHAIN_FILE="$EGE_DIR/cmake/toolchains/mingw-w64.cmake" \
        -DEGE_ENABLE_CAMERA_CAPTURE=ON \
        -DEGE_BUILD_TEST=OFF \
        -DEGE_BUILD_DEMO=OFF \
        -DEGE_BUILD_TEMP=OFF
    cmake --build "$linux_build" --target xege --parallel 3
    cmake -E make_directory "$RELEASE_DIR/lib/mingw-w64-debian"
    cp "$linux_build/libgraphics.a" \
        "$RELEASE_DIR/lib/mingw-w64-debian/libgraphics.a"
    python3 "$EGE_DIR/utils/record-mingw-toolchain.py" \
        --compiler x86_64-w64-mingw32-g++ --output "$RELEASE_DIR/lib/mingw-w64-debian"
    prepare_package_smoke
    echo "Created and verified MinGW library: $RELEASE_DIR/lib/mingw-w64-debian/libgraphics.a"
else
    bash -l "$EGE_DIR/utils/release-msvc.sh"
fi

echo "All tasks completed successfully."
