#pragma once

namespace ege {
namespace test {
namespace text_samples {

const int kFontHeight = 24;
#if defined(_WIN32)
const char kFontFace[] = "Microsoft YaHei";
#elif defined(__APPLE__)
const char kFontFace[] = "Heiti SC";
#else
const char kFontFace[] = "Noto Sans CJK SC";
#endif

struct Sample {
    const char* name;
    const wchar_t* text;
};

const char kAscii[] = "EGE 123";
const Sample kSamples[] = {
    {"ascii", L"EGE 123"},
    {"chinese", L"\u539f\u751f\u6587\u5b57"},
    {"mixed", L"EGE \u7ed8\u56fe"},
    {"empty", L""}
};

} // namespace text_samples
} // namespace test
} // namespace ege
