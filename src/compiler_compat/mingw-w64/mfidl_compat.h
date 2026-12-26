#pragma once

/*
 * mingw-w64 < 10.0.0 compatibility declarations for Media Foundation headers.
 *
 * mfidl.h in these toolchains does not declare MFCreateDeviceSource even though
 * mf.lib exports it.  The declaration was added to mfidl.idl in mingw-w64
 * v10.0.0; older MinGW toolchains therefore need this build-time shim.
 * The RedPanda GCC 11.4 distribution uses mingw-w64 9 headers with default
 * WINVER below Windows 7. In that configuration MFEnumDeviceSources is hidden
 * behind the WINVER guard, although libmf.a exports it. Declare that exact
 * ABI as well; the runtime camera backend still requires Media Foundation
 * and this does not provide compatibility with Windows XP.
 *
 * This header is private to the build and is force-included only into ccap's
 * Media Foundation translation unit.  MSVC and newer mingw-w64 headers never
 * see an active declaration here.
 */
#if defined(_WIN32) && defined(__MINGW32__) && \
    (!defined(__MINGW64_VERSION_MAJOR) || __MINGW64_VERSION_MAJOR < 10)

#include <mfapi.h>
#include <mfidl.h>

extern "C" HRESULT WINAPI MFCreateDeviceSource(IMFAttributes *pAttributes, IMFMediaSource **ppSource);

#if defined(WINVER) && WINVER < 0x0601
extern "C" HRESULT WINAPI MFEnumDeviceSources(
    IMFAttributes *pAttributes, IMFActivate ***pppSourceActivate, UINT32 *pcSourceActivate);
#endif

#endif
