# Native backend test matrix

This matrix makes the implemented native surface auditable without claiming
that every legacy Win32-compatible API has a native equivalent. `Runtime` means a
deterministic executable assertion; `Compile/link` means every public header is
compiled and linked against `xege`; `Platform exclusion` is a checked build
condition, not a pass by omission.

## Required public tests

[`unit.color`](../unit/color/README.md) checks channels, grayscale, HSL/HSV,
premultiplication and blending.
[`api.pixel`](../unit/pixel/README.md) checks an offscreen viewport, pixel writes
and direct buffer access. [`api.image`](../unit/image/README.md) checks creation,
resizing and independent subimage ownership. Oversized resize failures are
exercised only on backends that reject the dimensions before allocation.
[`api.primitives`](../unit/primitives/README.md) checks lines, rectangles,
circles, ellipses, polygons, pen and fill changes, clipping and XOR redraws.
[`api.putimage`](../unit/putimage/README.md) checks full and partial copies,
clipping, integer scaling, rotation, color keys, three source alpha formats
and source preservation.
[`api.codec`](../unit/codec/README.md) decodes independent PNG, BMP, GIF and
JPEG fixtures, checks requested dimensions and scaled pixels, and verifies
alpha PNG and odd-width BMP output, including BMP row layout. It reloads a
valid BMP on the same image after each file or dimension error.
[`api.path`](../unit/path/README.md) checks transform order, per-image state,
independent path copies, bounds, hit testing and viewport-relative fills.
[`api.text`](../unit/text/README.md) checks ASCII, Chinese, mixed and empty
strings, alignment offsets and clipped rendering against an unclipped image.
The [five visual cases](../visual/README.md) exercise alpha blending, clipping,
rotation, paths and text. Each writes and decodes its own PNG. Review complete
images separately using the matching backend and font.
[`unit.utility`](../unit/utility/README.md) covers
random sequences, vector math, compression and code page selection. The
separate `internal.utility` executable tests private encoding helpers.
[Source compatibility](../cmake/README.md) adds `api.sdk` against the source
build and `native.public_headers_en`, `native.public_headers_zh` on all three
platforms. The root project also requires `cmake.source_cxx17` to build
the library alone. The standalone SDK project runs `sdk.consumer` against a
selected archive. Both builds and the test executables use C++17.
Each required source test must run exactly once per XEGE test job.
The [report check](../common/check_ctest.py) rejects missing,
duplicate, disabled, skipped and failed cases.

| Backend | Required test jobs | [Third-stage evidence](../README.md#第三批验收记录) for the original eight cases |
| --- | --- | --- |
| Windows GDI | [MSVC](../../.github/workflows/msvc-build.yml) v142 and v143, v145 when available, [MSYS2](../../.github/workflows/mingw-windows-build.yml) Debug and Release | [Cross-compiled and linked](../cmake/README.md#windows-x64-交叉构建) x64 Release using MinGW-w64. Windows execution pending |
| macOS Core Graphics | [AppleClang](../../.github/workflows/macos-native-coregraphics-build.yml) Debug and Release | arm64 Debug and Release and Rosetta x86_64 Release all failed `unit.color`, `api.pixel`, `api.image`, `unit.utility` and `api.putimage`. The other three passed. See the separate [UBSan findings](../unit/codec/README.md#缩放动态检查) for scaled image loading |
| Linux Cairo | [Ubuntu 24.04](../../.github/workflows/linux-native-cairo-build.yml) Release with Xvfb | Linux execution pending. A macOS Cairo probe reproduced all five failures and also failed `api.primitives` on circles and ellipses |

[Fourth-stage evidence](../README.md#第四批验收记录) separates the source build
from the packaged SDK. That stage had 13 common cases. Linux and macOS also
require the direct exit, explicit close and music cases. Window testing remains
opt-in. The Linux job enables it under Xvfb.

[Fifth-stage evidence](../README.md#第五批验收记录) covers the C++17 build,
path and text APIs and [five scenes](../visual/reference/README.md).
All 23 required cases ran once per local macOS and Debian job. Clipping and
rotation failed in both the source and SDK runs. Windows registered all 20
common cases and linked the test programs. See the [Windows runs](../WINDOWS.md)
for subsequent execution results.

The Windows correctness job now requires 40 cases. The sixteen Windows-only
[offscreen drawing cases](../WINDOWS.md#绘图目标与分支复测) carry the `drawing` label.
They check primitives, brushes, pixels, image transfers, paths, rotation, text,
clipping, control hit testing, drawing state isolation, encoding and image
decoding from files, memory and embedded resources.
The headless input case checks mouse message conversion. The music case seeks
within a silent WAV without playing it. The unopened camera case checks both
build configurations without enumerating or opening capture devices.
The `native.camera_frame_copy` case uses synthetic BGRA rows with and without padding,
including invalid sizes and strides. It runs with camera support enabled or disabled.
The [Windows GUI job](../../.github/workflows/windows-native-gui-build.yml)
checks nine opt-in cases separately using the `window` label and a JUnit allowlist in
[check_ctest.py](../common/check_ctest.py). These cover benchmark inputs, public
reinitialization, captured client pixels, both process exits, window reopening,
page flips with a cropped client area, input messages sent to a hidden test window
and the lifecycle and screen buffer of a private console.

For the release record, attach all three platforms' run links for the same
revision. Download `xege-report-<job>-<config>` and open `xege-tests.html`
offline. Both passing and failing CTest runs with valid JUnit output produce
this [Chinese report](../common/README.md#中文离线报告). A failed required-case
check still fails the job. On failure, inspect `xege-tests-<job>-<config>`
for the original XML, CTest logs and generated files.
See [local reproduction](../common/README.md#必测用例检查).

[Sixth-stage report checks](../common/README.md#第六阶段-c1-报告检查复核)
exercised all three required lists with synthetic XML on macOS. The checker
also rejected three historical reports that contained all required names
but included failures. Hosted jobs and artifact downloads remain separate
acceptance items.

[The hosted-record check](../common/README.md#第六阶段-c2c3-待验证据) found no runs
for the initial revision `82cb1d6` and no matching failure artifacts. C2 and C3
remain open pending candidate results and verified downloads.

## Native contracts

| Area | Evidence | Native macOS/Linux coverage |
| --- | --- | --- |
| Public C/C++ headers (English and Chinese) | `native.public_headers_en`, `native.public_headers_zh` | Compile/link |
| CPU pixel surface and raster operation core | `native.pixel_surface`, `native.coregraphics_surface`, `native.coregraphics_render_target`, `native.cairo_render_target` | Runtime |
| Public pixel, primitive, viewport and blit APIs | `native.ege_raster_image_contract` | Runtime, exact pixel assertions |
| Enhanced GDI+-compatible API (curves, paths, transforms, gradients and textures) | `native.ege_enhanced_api_contract` calls every public enhanced declaration and overload | Compile/link plus deterministic geometry, pixel, invalid-input and lifetime assertions |
| Save/decode image APIs | `native.ege_raster_image_contract` produces `raster-contract.png` and `.bmp`, then decodes and recognises line/shape pixels | Runtime + visual artifact |
| Text/fonts, colour conversion, deterministic RNG and compression | `native.ege_text_utility_contract` | Runtime |
| Control-tree focus lifetime | `native.ege_control_focus_contract` | Required on all three platforms. Detach, reparent, destroy intermediate and focused nodes, destroy roots and rebuild while the old subtree survives |
| MUSIC file/error lifecycle | `native.ege_music_contract` | macOS only. Tests a generated silent WAV and missing or corrupt files without audible playback. |
| [MUSIC link and failed open](../integration/music/README.md) | `integration.music` | Required on macOS and Linux. Linux builds the client in CTest so link errors are reported separately. Windows only compiles and links to avoid calling MCI by default. |
| Process teardown | `native.ege_process_exit_contract`, `native.ege_process_close_contract` | Separate subprocesses check progress and status 42 with and without explicit close. Required on macOS and Linux. Windows uses the opt-in window suite |
| Global canvas and public API | `native.ege_api_smoke` produces `ege-api-headless.png` | Runtime without AppKit/X11; saved image is decoded and checked pixel-by-pixel |
| Native window/options/event bridge | `native.mac_window_smoke`, `native.linux_window_smoke` cover sizing, presentation, keyboard/text, mouse/wheel/double-click and close veto | Opt-in with `EGE_ENABLE_WINDOW_TESTS=ON`; Linux CI runs the Xlib test under Xvfb |
| Public Objective-C++ header interop | `native.public_objcxx_headers` compiles EGE/AppKit headers in both include orders | Headless; part of the default CTest suite |
| [Public window re-open](../integration/lifecycle/README.md#窗口重开和候选版对照) | `native.ege_window_reopen_contract` | Opt-in. Inspect the native decoration request after close and re-open, resize the canvas and read back its new corner |
| [System vs. explicit resize](../integration/lifecycle/README.md#系统调整尺寸与主动调整尺寸) | `native.ege_window_resize_contract` | Opt-in AppKit and X11. A system resize retains the overlapping canvas and clears the added area. An explicit resize clears the page |
| Public close adapter | `native.public_close_callback_contract` verifies the public `SetCloseHandler` notification in a sentinel child process | Visible manual opt-in only; the sentinel detects accidental `exit(0)` during teardown |
| Demo programs | `demos` build target; optional `demo.*.launch` tests | Build-only by default; visible launches require `EGE_ENABLE_WINDOW_TESTS=ON` |
| CMake backend, cross toolchain and macOS release contracts | `cmake.backend_default_contract`, `cmake.mingw_toolchain_contract`, `cmake.macos_release_contract` | Configure/build plus static release-path and macOS 11.0 deployment-target assertions |
| macOS prebuilt SDK | `Release Package` and `macOS Native CoreGraphics Build` workflows | Universal `arm64`/`x86_64` archive validation and all-demo link against the packaged CMake configuration |
| Windows compatibility | `cmake.mingw_toolchain_contract` plus Windows/Linux workflows | The local contract validates toolchain isolation and only configures when a compiler exists; actual library/demo builds belong to Windows or Linux-MinGW CI |
| Camera samples | `camera_base`, `camera_wave`; enabling camera capture requires the `3rdparty/ccap` sources to already be present (normally via a recursive submodule checkout; CMake never initializes the submodule) | Compile/link in the `demos` target; live camera startup is an explicit hardware test so ordinary CTest does not access devices or show permission UI |
| Linux camera capture bridge | `native.ege_camera_capture_virtual` | Opt-in `/dev/video99` placeholder plus userspace V4L2 emulation covers device enumeration, format negotiation, mmap streaming, YUYV-to-BGRA conversion, `CameraFrame`/`IMAGE` and saved-PNG assertions; enabled in Linux CI without camera hardware |
| `graph_star` | Windows screensaver with Win32 preview-parent APIs | Windows-only exclusion on macOS/Linux |
| Linux native backend | `Linux native Cairo build` workflow | Recursive ccap checkout, ccap tests with a virtual V4L2 camera, Cairo/Xlib build, public and native XEGE tests, camera demos, Xvfb window integration and dependency-boundary check |

## Acceptance commands

```sh
git submodule update --init --recursive 3rdparty/ccap
cmake -S . -B build/mac-tests \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 \
  -DEGE_DEFAULT_BACKEND=COREGRAPHICS \
  -DEGE_ENABLE_CAMERA_CAPTURE=ON \
  -DEGE_BUILD_TEST=ON \
  -DEGE_BUILD_DEMO=ON \
  -DEGE_BUILD_TEMP=OFF \
  -DEGE_ENABLE_WINDOW_TESTS=OFF
cmake --build build/mac-tests --parallel 4
cmake --build build/mac-tests --target demos --parallel 4
ctest --test-dir build/mac-tests --output-on-failure
```

Native tests carry the `native` label and module labels. Use `-L '^headless$'`
to exclude opt-in window and virtual device tests, or add `-L '^native$'` to
select only the headless native tests. Each test writes its own files under
`build/mac-tests/test-artifacts/Release/<test-name>/`. Both the offscreen
raster contract and the `initgraph` global-canvas contract render without a
window, encode their result, decode it through EGE, and assert characteristic
pixels. Default test commands must never enable `EGE_ENABLE_WINDOW_TESTS`.

Linux CI uses the equivalent Cairo configuration with
`EGE_ENABLE_WINDOW_TESTS=ON`, `EGE_ENABLE_CAMERA_TESTS=ON`, and runs CTest
inside `xvfb-run`.

Known exclusions are part of the contract: `sys_edit`, Win32 handles/resources,
`graph_star`, live camera permission/device behavior, audible output and
Intel-Mac runtime are not covered by the default native suite. Advanced text
shaping is intentionally outside the minimal Cairo toy-font backend.
