#pragma once

#include "test_support.h"

#ifdef _WIN32
#include <windows.h>

namespace ege::test
{

class LockedSaveFile final
{
public:
    LockedSaveFile()
    {
        if (!EGE_CHECK(GetTempFileNameA(".", "ege", 0, path) != 0)) {
            path[0] = '\0';
            return;
        }
        handle = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (!EGE_CHECK(handle != INVALID_HANDLE_VALUE)) {
            return;
        }
        locked = LockFileEx(handle, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0, 4096, 0, &overlap) != 0;
        EGE_CHECK(locked);
    }

    LockedSaveFile(const LockedSaveFile&)            = delete;
    LockedSaveFile& operator=(const LockedSaveFile&) = delete;

    ~LockedSaveFile()
    {
        if (locked) {
            UnlockFileEx(handle, 0, 4096, 0, &overlap);
        }
        if (handle != INVALID_HANDLE_VALUE) {
            CloseHandle(handle);
        }
        if (path[0] != '\0') {
            EGE_CHECK(DeleteFileA(path) != 0);
        }
    }

    bool unlock()
    {
        if (!EGE_CHECK(UnlockFileEx(handle, 0, 4096, 0, &overlap) != 0)) {
            return false;
        }
        locked = false;
        return true;
    }

    bool empty() const
    {
        LARGE_INTEGER size = {};
        return EGE_CHECK(GetFileSizeEx(handle, &size) != 0) && size.QuadPart == 0;
    }

    char path[MAX_PATH] = {};
    bool locked         = false;

private:
    HANDLE     handle  = INVALID_HANDLE_VALUE;
    OVERLAPPED overlap = {};
};

} // namespace ege::test
#endif
