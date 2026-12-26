#include "test_support.h"

#include <cerrno>
#include <sys/stat.h>

namespace {

const char* const missingFile = "music-not-present.wav";

bool confirmMissingFile()
{
    struct stat info;
    errno = 0;
    const int result = stat(missingFile, &info);
    const int error = errno;
    if (!EGE_CHECK(result == -1 && error == ENOENT)) {
        std::cerr << "expected absent input=" << missingFile << " stat=" << result
                  << " errno=" << error << '\n';
        return false;
    }
    return true;
}

bool checkNotOpen(ege::MUSIC& music, const char* stage)
{
    const bool closed = EGE_CHECK_EQ(music.IsOpen(), 0);
    const bool idle = EGE_CHECK_EQ(music.GetPlayStatus(), ege::MUSIC_MODE_NOT_OPEN);
    if (!closed || !idle) {
        std::cerr << stage << " input=" << missingFile << '\n';
    }
    return closed && idle;
}

void testMissingFile(const char* construction)
{
    if (!confirmMissingFile()) {
        return;
    }

    const int before = ege_test::failures();
    ege::MUSIC music;
    if (!checkNotOpen(music, "new MUSIC")) {
        return;
    }

    const DWORD result = music.OpenFile(missingFile);
    EGE_CHECK(result != 0);
    const bool notOpen = checkNotOpen(music, "after failed OpenFile");
    if (result != 0 && notOpen) {
        EGE_CHECK_EQ(music.Play(), MUSIC_ERROR);
        checkNotOpen(music, "after rejected Play");
    }

    EGE_CHECK_EQ(music.Close(), 0U);
    checkNotOpen(music, "after Close");
    if (ege_test::failures() != before) {
        std::cerr << construction << " input=" << missingFile << " OpenFile=" << result << '\n';
    }
}

} // namespace

int main()
{
    testMissingFile("first construction");
    testMissingFile("construction after destruction");
    return ege_test::finish("integration.music");
}
