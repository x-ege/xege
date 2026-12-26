#include "ege_head.h"
#include "ege_common.h"

#include <cstdarg>
#include <cstring>
#include <cwchar>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>
#ifndef _WIN32
#include <cerrno>
#include <locale.h>
#ifdef __APPLE__
#include <xlocale.h>
#endif
#endif

namespace ege
{

//------------------------------------------------------------------------------
//                               Static Variables
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
//                         Static Function Declarations
//------------------------------------------------------------------------------

static void ege_drawtext_p(const wchar_t* textstring, float x, float y,  PIMAGE img);
static unsigned int private_gettextmode(PIMAGE img);
static UINT horizontalAlignToDrawTextFormat(int horizontalAlign);
static Point private_escapementToOffset(int textHeight, int textEscapement);
static void private_textOutAtCurPos(PIMAGE img, const wchar_t* text);
static void private_textout(PIMAGE img, const wchar_t* text, int x, int y);

static TextHAlign toRenderTextHAlign(int horizontal)
{
    return horizontal == CENTER_TEXT ? TEXT_CENTER
        : horizontal == RIGHT_TEXT ? TEXT_RIGHT : TEXT_LEFT;
}

static TextVAlign toRenderTextVAlign(int vertical)
{
    return vertical == CENTER_TEXT ? TEXT_MIDDLE
        : vertical == BOTTOM_TEXT ? TEXT_BOTTOM : TEXT_TOP;
}

static int cachedCharacterWidth(RenderTarget* target, wchar_t character,
    std::unordered_map<wchar_t, int>& widths)
{
    const auto found = widths.find(character);
    if (found != widths.end()) {
        return found->second;
    }

    const wchar_t text[] = {character, L'\0'};
    const int width = std::max(0, target->getTextWidth(text));
    widths.emplace(character, width);
    return width;
}

void EGEAPI ege_drawtext(const char* text, float x, float y, PIMAGE pimg);
void EGEAPI ege_drawtext(const wchar_t* text, float x, float y, PIMAGE pimg);

//------------------------------------------------------------------------------
//                               Global Functions
//------------------------------------------------------------------------------

void outtext(const char* text, PIMAGE pimg)
{
    const std::wstring& textstring_w = mb2w(text);
    outtext(textstring_w.c_str(), pimg);
}

void outtext(const wchar_t* text, PIMAGE pimg)
{
    PIMAGE img = CONVERT_IMAGE(pimg);

    if (img) {
        private_textOutAtCurPos(img, text);
    }
    CONVERT_IMAGE_END;
}

void outtext(char c, PIMAGE pimg)
{
    char str[10] = {c};
    outtext(str, pimg);
}

void outtext(wchar_t c, PIMAGE pimg)
{
    wchar_t str[10] = {c};
    outtext(str, pimg);
}

void outtextxy(int x, int y, const char* text, PIMAGE pimg)
{
    const std::wstring& textstring_w = mb2w(text);
    outtextxy(x, y, textstring_w.c_str(), pimg);
}

void outtextxy(int x, int y, const wchar_t* text, PIMAGE pimg)
{
    PIMAGE img = CONVERT_IMAGE(pimg);

    if (img) {
        private_textout(img, text, x, y);
    }
    CONVERT_IMAGE_END;
}

void outtextxy(int x, int y, char c, PIMAGE pimg)
{
    char str[10] = {c};
    outtextxy(x, y, str, pimg);
}

void outtextxy(int x, int y, wchar_t c, PIMAGE pimg)
{
    wchar_t str[10] = {c};
    outtextxy(x, y, str, pimg);
}

void outtextrect(int x, int y, int w, int h, const char* text, PIMAGE pimg)
{
    const std::wstring& textstring_w = mb2w(text);
    outtextrect(x, y, w, h, textstring_w.c_str(), pimg);
}

void outtextrect(int x, int y, int w, int h, const wchar_t* text, PIMAGE pimg)
{
    PIMAGE img = CONVERT_IMAGE(pimg);

    if (img) {
        if (img->getNativeRenderTarget()) {
            if (text && *text && w > 0 && h > 0) {
                std::vector<std::wstring> lines;
                std::wstring current;
                int currentWidth = 0;
                std::unordered_map<wchar_t, int> characterWidths;
                for (const wchar_t* cursor = text; ; ++cursor) {
                    wchar_t character = *cursor;
                    if (character == L'\r') continue;
                    if (character == L'\t') character = L' ';
                    if (character == L'\n' || character == L'\0') {
                        lines.push_back(current);
                        current.clear();
                        currentWidth = 0;
                        if (character == L'\0') break;
                        continue;
                    }

                    const int characterWidth = cachedCharacterWidth(
                        img->getNativeRenderTarget(), character, characterWidths);
                    current.push_back(character);
                    currentWidth += characterWidth;
                    if (current.size() > 1 && currentWidth > w) {
                        current.pop_back();
                        lines.push_back(current);
                        current.clear();
                        currentWidth = 0;
                        if (character != L' ') {
                            current.push_back(character);
                            currentWidth = characterWidth;
                        }
                    }
                }

                const int lineHeight = std::max(1, img->getNativeRenderTarget()->getTextHeight(L"Ag"));
                const int blockHeight = static_cast<int>(lines.size()) * lineHeight;
                int topOffset = 0;
                if (img->m_texttype.vert == CENTER_TEXT) topOffset = (h - blockHeight) / 2;
                else if (img->m_texttype.vert == BOTTOM_TEXT) topOffset = h - blockHeight;

                int oldLeft, oldTop, oldRight, oldBottom, oldClip;
                img->getNativeRenderTarget()->getViewport(
                    &oldLeft, &oldTop, &oldRight, &oldBottom, &oldClip);
                const int boxLeft = oldLeft + x;
                const int boxTop = oldTop + y;
                const int previousClipLeft = oldClip ? oldLeft : 0;
                const int previousClipTop = oldClip ? oldTop : 0;
                const int previousClipRight = oldClip ? oldRight : img->m_width;
                const int previousClipBottom = oldClip ? oldBottom : img->m_height;
                const int clipLeft = std::max(previousClipLeft, boxLeft);
                const int clipTop = std::max(previousClipTop, boxTop);
                const int clipRight = std::min(previousClipRight, boxLeft + w);
                const int clipBottom = std::min(previousClipBottom, boxTop + h);

                if (clipLeft < clipRight && clipTop < clipBottom) {
                    img->getNativeRenderTarget()->setViewport(clipLeft, clipTop, clipRight, clipBottom, true);
                    img->getNativeRenderTarget()->setTextJustify(TEXT_LEFT, TEXT_TOP);
                    for (size_t lineIndex = 0; lineIndex < lines.size(); ++lineIndex) {
                        const int lineWidth = img->getNativeRenderTarget()->getTextWidth(lines[lineIndex].c_str());
                        int lineX = boxLeft;
                        if (img->m_texttype.horiz == CENTER_TEXT) lineX += (w - lineWidth) / 2;
                        else if (img->m_texttype.horiz == RIGHT_TEXT) lineX += w - lineWidth;
                        const int lineY = boxTop + topOffset + static_cast<int>(lineIndex) * lineHeight;
                        if (lineY < boxTop + h && lineY + lineHeight > boxTop) {
                            img->getNativeRenderTarget()->drawText(
                                static_cast<float>(lineX - clipLeft),
                                static_cast<float>(lineY - clipTop),
                                lines[lineIndex].c_str());
                        }
                    }
                    img->getNativeRenderTarget()->setTextJustify(
                        toRenderTextHAlign(img->m_texttype.horiz),
                        toRenderTextVAlign(img->m_texttype.vert));
                    img->getNativeRenderTarget()->setViewport(
                        oldLeft, oldTop, oldRight, oldBottom, oldClip != 0);
                }
            }
        } else {
#ifdef _WIN32
        if ((text == NULL) || (w <= 0) || (h <= 0)) {
            return;
        }

        // DrawTextW 要求必须设置的三个对齐标志
        UINT textAlignMode = GetTextAlign(img->m_hDC);
        SetTextAlign(img->m_hDC, TA_TOP | TA_LEFT | TA_NOUPDATECP);

        UINT format = 0;
        format |= horizontalAlignToDrawTextFormat(img->m_texttype.horiz);
        format |= DT_NOPREFIX | DT_WORDBREAK | DT_EDITCONTROL | DT_EXPANDTABS;

        RECT rect = {x, y, x + w, y + h};

        // 原裁剪区域
        HRGN oldClicRgn = NULL;
        int  oldClicRegionStatus = 0;
        bool needRestoreClipRegion = false;

        int topOffset = 0;

        // 通过垂直方向上的偏移实现对齐
        if (img->m_texttype.vert != TOP_TEXT) {
            // 测量实际输出时的文本区域
            RECT measureRect = rect;
            DrawTextW(img->m_hDC, text, -1, &measureRect, format | DT_CALCRECT);

            int heightDiff = rect.bottom - measureRect.bottom;

            // 根据文本对齐方式偏移
            if(img->m_texttype.vert == BOTTOM_TEXT) {
                topOffset = heightDiff;
            } else if (img->m_texttype.vert == CENTER_TEXT) {
                topOffset = heightDiff / 2;
            }

            // 文本输出区域向上偏移，通过创建裁剪区域交集保持原来的文本框裁剪范围
            if (topOffset < 0) {
                // 记录原来的裁剪区域
                needRestoreClipRegion = true;
                oldClicRgn =  CreateRectRgnIndirect(&rect);
                oldClicRegionStatus = GetClipRgn(img->m_hDC, oldClicRgn);

                IntersectClipRect(img->m_hDC, rect.left, rect.top, rect.right, rect.bottom);
            }
        }

        rect.top += topOffset;

        DrawTextW(img->m_hDC, text, -1, &rect, format);

        // 恢复文本对齐方式
        SetTextAlign(img->m_hDC, textAlignMode);

        // 恢复裁剪区域
        if (needRestoreClipRegion) {
            if (oldClicRegionStatus == 0) {
                SelectClipRgn(img->m_hDC, NULL);
            } else if (oldClicRegionStatus == 1) {
                SelectClipRgn(img->m_hDC, oldClicRgn);
            } else {
                HRGN rgn = NULL;
                if (img->m_enableclip) {
                    rgn = CreateRectRgn(img->m_vpt.left, img->m_vpt.top, img->m_vpt.right, img->m_vpt.bottom);
                } else {
                    rgn = CreateRectRgn(0, 0, img->m_width, img->m_height);
                }
                SelectClipRgn(img->m_hDC, rgn);
                DeleteObject(rgn);
            }

            if (oldClicRgn != NULL) {
                DeleteObject(oldClicRgn);
            }
        }
#endif
        }
    }

    CONVERT_IMAGE_END;
}

#ifndef _WIN32
// Darwin's wide printf can reject a non-ASCII wide format itself under the
// default C locale. Other POSIX libcs can reject UTF-8 narrow arguments in
// a wide format. Preserve the caller's formatting locale on the fast path;
// on encoding failure only, retry with a private UTF-8 LC_CTYPE category.
// Do not change the application's global locale or its numeric formatting.
static bool formatNativeWideText(wchar_t* buffer, size_t capacity,
                                 const wchar_t* format, va_list args)
{
    buffer[0] = L'\0';
    va_list copy;
    va_copy(copy, args);
    errno = 0;
    int written = vswprintf(buffer, capacity, format, copy);
    int formatError = errno;
    va_end(copy);

    if (written < 0 && formatError == EILSEQ) {
        locale_t current = uselocale((locale_t)0);
        locale_t base = current ? duplocale(current) : (locale_t)0;
        if (base) {
#ifdef __APPLE__
            locale_t utf8 = newlocale(LC_CTYPE_MASK, "UTF-8", base);
#else
            locale_t utf8 = newlocale(LC_CTYPE_MASK, "C.UTF-8", base);
#endif
            if (utf8) {
                va_copy(copy, args);
#ifdef __APPLE__
                written = vswprintf_l(buffer, capacity, utf8, format, copy);
#else
                locale_t previous = uselocale(utf8);
                if (previous) {
                    written = vswprintf(buffer, capacity, format, copy);
                    uselocale(previous);
                }
#endif
                va_end(copy);
                freelocale(utf8);
            } else {
                freelocale(base);
            }
        }
    }

    if (written < 0 || static_cast<size_t>(written) >= capacity) {
        // Never render stale or unterminated text on formatting failure.
        buffer[0] = L'\0';
        return false;
    }
    return true;
}
#endif

// NOTE: xyprintf 和 rectprintf 的 const char* 版本理论上可能出问题, 某种编码下可能出现一个字节值为 0x25, 也就是 '%',
// 导致 printf 内部处理出错. 但出这种错的机会应该极少, 故先不处理.

void xyprintf(int x, int y, const char* format, ...)
{
    va_list v;
    va_start(v, format);
    {
        struct _graph_setting* pg = &graph_setting;
        char* buff = (char*)pg->g_t_buff;
#if defined(_MSC_VER) && (_MSC_VER >= 1400)
        size_t bufferCount = sizeof(pg->g_t_buff);
        vsprintf_s(buff, bufferCount, format, v);
#else
        vsnprintf(buff, sizeof(pg->g_t_buff), format, v);
#endif
        outtextxy(x, y, buff);
    }
    va_end(v);
}

void xyprintf(int x, int y, const wchar_t* format, ...)
{
    va_list v;
    va_start(v, format);
    {
        struct _graph_setting* pg = &graph_setting;
        wchar_t* buff = (wchar_t*)pg->g_t_buff;

#if defined(_MSC_VER) && (_MSC_VER >= 1400)
        size_t bufferCount = sizeof(pg->g_t_buff) / sizeof(wchar_t);
        vswprintf_s(buff, bufferCount, format, v);
#elif defined(_WIN32)
        vswprintf(buff, format, v);
#else
        if (!formatNativeWideText(buff, sizeof(pg->g_t_buff) / sizeof(wchar_t), format, v)) {
            va_end(v);
            return;
        }
#endif
        outtextxy(x, y, buff);
    }
    va_end(v);
}

void rectprintf(int x, int y, int w, int h, const char* format, ...)
{
    va_list v;
    va_start(v, format);
    {
        struct _graph_setting* pg = &graph_setting;
        char* buff = (char*)pg->g_t_buff;
#if defined(_MSC_VER) && (_MSC_VER >= 1400)
        size_t bufferCount = sizeof(pg->g_t_buff);
        vsprintf_s(buff, bufferCount, format, v);
#else
        vsnprintf(buff, sizeof(pg->g_t_buff), format, v);
#endif
        outtextrect(x, y, w, h, buff);
    }
    va_end(v);
}

void rectprintf(int x, int y, int w, int h, const wchar_t* format, ...)
{
    va_list v;
    va_start(v, format);
    {
        struct _graph_setting* pg = &graph_setting;
        wchar_t* buff = (wchar_t*)pg->g_t_buff;
#if defined(_MSC_VER) && (_MSC_VER >= 1400)
        size_t bufferCount = sizeof(pg->g_t_buff) / sizeof(wchar_t);
        vswprintf_s(buff, bufferCount, format, v);
#elif defined(_WIN32)
        vswprintf(buff, format, v);
#else
        if (!formatNativeWideText(buff, sizeof(pg->g_t_buff) / sizeof(wchar_t), format, v)) {
            va_end(v);
            return;
        }
#endif
        outtextrect(x, y, w, h, buff);
    }
    va_end(v);
}

int textwidth(const char* text, PCIMAGE pimg)
{
    const std::wstring& textstring_w = mb2w(text);
    return textwidth(textstring_w.c_str(), pimg);
}

int textwidth(const wchar_t* text, PCIMAGE pimg)
{
    PCIMAGE img = CONVERT_IMAGE_CONST(pimg);
    if (img) {
        if (img->getNativeRenderTarget()) {
            const int width = img->getNativeRenderTarget()->getTextWidth(text);
            CONVERT_IMAGE_END;
            return width;
        }
#ifdef _WIN32
        SIZE sz;
        GetTextExtentPoint32W(img->m_hDC, text, (int)lstrlenW(text), &sz);
        CONVERT_IMAGE_END;
        return sz.cx;
#endif
    }
    CONVERT_IMAGE_END;
    return 0;
}

int textwidth(char c, PCIMAGE pimg)
{
    char str[2] = {c};
    return textwidth(str, pimg);
}

int textwidth(wchar_t c, PCIMAGE pimg)
{
    wchar_t str[2] = {c};
    return textwidth(str, pimg);
}

int textheight(const char* text, PCIMAGE pimg)
{
    const std::wstring& textstring_w = mb2w(text);
    return textheight(textstring_w.c_str(), pimg);
}

int textheight(const wchar_t* text, PCIMAGE pimg)
{
    PCIMAGE img = CONVERT_IMAGE_CONST(pimg);
    if (img) {
        if (img->getNativeRenderTarget()) {
            const int height = img->getNativeRenderTarget()->getTextHeight(text);
            CONVERT_IMAGE_END;
            return height;
        }
#ifdef _WIN32
        SIZE sz;
        GetTextExtentPoint32W(img->m_hDC, text, (int)lstrlenW(text), &sz);
        CONVERT_IMAGE_END;
        return sz.cy;
#endif
    }
    CONVERT_IMAGE_END;
    return 0;
}

int textheight(char c, PCIMAGE pimg)
{
    char str[2] = {c};
    return textheight(str, pimg);
}

int textheight(wchar_t c, PCIMAGE pimg)
{
    wchar_t str[2] = {c};
    return textheight(str, pimg);
}

void measuretext(const char* text, float* width, float* height, PCIMAGE pimg)
{
    const std::wstring& textstring_w = mb2w(text);
    measuretext(textstring_w.c_str(), width, height, pimg);
}

void measuretext(const wchar_t* text, float* width, float* height, PCIMAGE pimg)
{
    float textWidth = 0.0f, textHeight = 0.0f;
    PCIMAGE img = CONVERT_IMAGE_CONST(pimg);
    if (!isEmpty(text) && img && img->getNativeRenderTarget()) {
        img->getNativeRenderTarget()->measureText(text, &textWidth, &textHeight);
    } else if (!isEmpty(text) && img && img->m_hDC) {
#ifdef EGE_GDIPLUS
        using namespace Gdiplus;

        HFONT hFont = (HFONT)GetCurrentObject(img->m_hDC, OBJ_FONT);
        Font font(img->m_hDC, hFont);

        Graphics graphics(img->m_hDC);

        StringFormat* format = StringFormat::GenericTypographic()->Clone();
        switch (img->m_texttype.horiz) {
        case LEFT_TEXT:   format->SetAlignment(StringAlignmentNear);    break;
        case CENTER_TEXT: format->SetAlignment(StringAlignmentCenter);  break;
        case RIGHT_TEXT:  format->SetAlignment(StringAlignmentFar);     break;
        default: break;
        }
        format->SetFormatFlags(StringFormatFlagsMeasureTrailingSpaces);

        int textLength = (int)wcslen(text);
        CharacterRange charRange(0, textLength);
        format->SetMeasurableCharacterRanges(1, &charRange);

        Gdiplus::RectF layoutRect(0, 0, 65535, 65535);
        Region region;
        if (graphics.MeasureCharacterRanges(text, textLength, &font, layoutRect, format, 1, &region) == Ok) {
            Gdiplus::RectF boundRect;
            if (region.GetBounds(&boundRect, &graphics) == Ok) {
                textWidth = boundRect.Width;
                textHeight = boundRect.Height;
            }
        }

        delete format;
#endif
    }

    if (width != NULL)
        *width = textWidth;

    if (height != NULL)
        *height = textHeight;

    CONVERT_IMAGE_END;
}

void measuretext(char c, float* width, float* height, PCIMAGE pimg)
{
    char str[2] = {c};
    measuretext(str, width, height, pimg);
}

void measuretext(wchar_t c, float* width, float* height, PCIMAGE pimg)
{
    wchar_t str[2] = {c};
    measuretext(str, width, height, pimg);
}

void ege_outtextxy(float x, float y, const char* text, PIMAGE pimg)
{
    ege_drawtext(text, x, y, pimg);
}

void ege_outtextxy(float x, float y, const wchar_t* text, PIMAGE pimg)
{
    ege_drawtext(text, x, y, pimg);
}

void ege_outtextxy(float x, float y, char c, PIMAGE pimg)
{
    char str[2] = {c, '\0'};
    ege_drawtext(str, x, y, pimg);
}

void ege_outtextxy(float x, float y, wchar_t c, PIMAGE pimg)
{
    wchar_t str[2] = {c, L'\0'};
    ege_drawtext(str, x, y, pimg);
}

void ege_xyprintf(float x, float y, const char* format, ...)
{
    va_list v;
    va_start(v, format);
    {
        struct _graph_setting* pg = &graph_setting;
        // 由于 ege_drawtext 同样使用这块缓冲区, 从中间开始写入以避免区域重叠造成转换失败
        const int bufferLength = sizeof(pg->g_t_buff) / sizeof(pg->g_t_buff[0]);
        char* buff = (char*)(pg->g_t_buff + bufferLength / 2);
#if defined(_MSC_VER) && (_MSC_VER >= 1400)
        size_t bufferCount = sizeof(pg->g_t_buff) / 2;
        vsprintf_s(buff, bufferCount, format, v);
#else
        vsnprintf(buff, sizeof(pg->g_t_buff) / 2, format, v);
#endif
        ege_outtextxy(x, y, buff);
    }
    va_end(v);
}

void ege_xyprintf(float x, float y, const wchar_t* format, ...)
{
    va_list v;
    va_start(v, format);
    {
        struct _graph_setting* pg = &graph_setting;
        wchar_t* buff = (wchar_t*)pg->g_t_buff;
#if defined(_MSC_VER) && (_MSC_VER >= 1400)
        size_t bufferCount = sizeof(pg->g_t_buff) / sizeof(wchar_t);
        vswprintf_s(buff, bufferCount, format, v);
#elif defined(_WIN32)
        vswprintf(buff, format, v);
#else
        if (!formatNativeWideText(buff, sizeof(pg->g_t_buff) / sizeof(wchar_t), format, v)) {
            va_end(v);
            return;
        }
#endif
        ege_outtextxy(x, y, buff);
    }
    va_end(v);
}

void settextjustify(int horiz, int vert, PIMAGE pimg)
{
    PIMAGE img = CONVERT_IMAGE(pimg);
    if (img) {
        img->m_texttype.horiz = horiz;
        img->m_texttype.vert = vert;
        if (img->getNativeRenderTarget()) {
            img->getNativeRenderTarget()->setTextJustify(
                toRenderTextHAlign(horiz), toRenderTextVAlign(vert));
        }
    }
    CONVERT_IMAGE_END;
}

void setfont(int height,
    int width,
    const char* typeface,
    int  escapement,
    int  orientation,
    int  weight,
    bool italic,
    bool underline,
    bool strikeOut,
    BYTE charSet,
    BYTE outPrecision,
    BYTE clipPrecision,
    BYTE quality,
    BYTE pitchAndFamily,
    PIMAGE pimg)
{
#ifdef _WIN32
    const std::wstring& wFace = mb2w(typeface);

    setfont(
        height,
        width,
        wFace.c_str(),
        escapement,
        orientation,
        weight,
        italic,
        underline,
        strikeOut,
        charSet,
        outPrecision,
        clipPrecision,
        quality,
        pitchAndFamily,
        pimg
    );
#else
    PIMAGE img = CONVERT_IMAGE(pimg);
    if (img && img->getNativeRenderTarget()) {
        const std::wstring wideFace = mb2w(typeface);
        const std::string utf8Face = w2utf8(wideFace.c_str());
        img->getNativeRenderTarget()->setFont(height, width, utf8Face.c_str(), escapement, orientation,
                                     weight, italic, underline, strikeOut);
        CONVERT_IMAGE_END;
        return;
    }
#endif
}

void setfont(int height,
    int width,
    const wchar_t* typeface,
    int escapement,
    int orientation,
    int weight,
    bool italic,
    bool underline,
    bool strikeOut,
    BYTE charSet,
    BYTE outPrecision,
    BYTE clipPrecision,
    BYTE quality,
    BYTE pitchAndFamily,
    PIMAGE pimg)
{
#ifdef _WIN32
    LOGFONTW lf = {0};
    lf.lfHeight = height;
    lf.lfWidth = width;
    lf.lfEscapement = escapement;
    lf.lfOrientation = orientation;
    lf.lfWeight = weight;
    lf.lfItalic = italic;
    lf.lfUnderline = underline;
    lf.lfStrikeOut = strikeOut;
    lf.lfCharSet = charSet;
    lf.lfOutPrecision = outPrecision;
    lf.lfClipPrecision = clipPrecision;
    lf.lfQuality = quality;
    lf.lfPitchAndFamily = pitchAndFamily;
    lstrcpyW(lf.lfFaceName, typeface);

    setfont(&lf, pimg);
#else
    PIMAGE img = CONVERT_IMAGE(pimg);
    if (img && img->getNativeRenderTarget()) {
        const std::string face = w2utf8(typeface);
        img->getNativeRenderTarget()->setFont(height, width, face.c_str(), escapement, orientation,
                                     weight, italic, underline, strikeOut);
        CONVERT_IMAGE_END;
        return;
    }
#endif
}

void setfont(int height,
    int width,
    const char* typeface,
    int escapement,
    int orientation,
    int weight,
    bool italic,
    bool underline,
    bool strikeOut,
    PIMAGE pimg)
{
#ifdef _WIN32
    setfont(height,
        width,
        typeface,
        escapement,
        orientation,
        weight,
        italic,
        underline,
        strikeOut,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH,
        pimg);
#else
    setfont(height, width, typeface, escapement, orientation, weight,
            italic, underline, strikeOut, 0, 0, 0, 0, 0, pimg);
#endif
}

void setfont(int height,
    int width,
    const wchar_t* typeface,
    int escapement,
    int orientation,
    int weight,
    bool italic,
    bool underline,
    bool strikeOut,
    PIMAGE pimg)
{
#ifdef _WIN32
    setfont(height,
        width,
        typeface,
        escapement,
        orientation,
        weight,
        italic,
        underline,
        strikeOut,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH,
        pimg);
#else
    setfont(height, width, typeface, escapement, orientation, weight,
            italic, underline, strikeOut, 0, 0, 0, 0, 0, pimg);
#endif
}

void setfont(int height, int width, const char* typeface, PIMAGE pimg)
{
#ifdef _WIN32
    setfont(height,
        width,
        typeface,
        0,
        0,
        FW_DONTCARE,
        FALSE,
        FALSE,
        FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH,
        pimg);
#else
    setfont(height, width, typeface, 0, 0, 0, false, false, false,
            0, 0, 0, 0, 0, pimg);
#endif
}

void setfont(int height, int width, const wchar_t* typeface, PIMAGE pimg)
{
#ifdef _WIN32
    setfont(height,
        width,
        typeface,
        0,
        0,
        FW_DONTCARE,
        FALSE,
        FALSE,
        FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH,
        pimg);
#else
    setfont(height, width, typeface, 0, 0, 0, false, false, false,
            0, 0, 0, 0, 0, pimg);
#endif
}

// NOTE: 按照 EGE 的 codepage 来转换 LOGFONTA::lfFaceName 似乎不太合规, 所以这里保留了原行为没有修改.
// 是否完全删除两个 LOGFONTA 版本的函数?

void setfont(const LOGFONTA* font, PIMAGE pimg)
{
    PIMAGE img = CONVERT_IMAGE(pimg);
    if (img) {
        if (img->getNativeRenderTarget() && font) {
            wchar_t wideFace[LF_FACESIZE] = {};
#ifdef _WIN32
            MultiByteToWideChar(CP_ACP, 0, font->lfFaceName, -1,
                                wideFace, LF_FACESIZE);
#else
            const std::wstring convertedFace = mb2w(font->lfFaceName);
            std::copy_n(convertedFace.c_str(),
                        std::min(convertedFace.size(), static_cast<size_t>(LF_FACESIZE - 1)),
                        wideFace);
#endif
            const std::string utf8Face = w2utf8(wideFace);
            img->getNativeRenderTarget()->setFont(font->lfHeight, font->lfWidth, utf8Face.c_str(),
                                         font->lfEscapement, font->lfOrientation, font->lfWeight,
                                         font->lfItalic != 0, font->lfUnderline != 0, font->lfStrikeOut != 0);
        } else {
#ifdef _WIN32
        HFONT hfont = CreateFontIndirectA(font);
        DeleteObject(SelectObject(img->m_hDC, hfont));
#endif
        }
    }
    CONVERT_IMAGE_END;
}

void setfont(const LOGFONTW* font, PIMAGE pimg)
{
    PIMAGE img = CONVERT_IMAGE(pimg);
    if (img) {
        if (img->getNativeRenderTarget() && font) {
            const std::string face = w2utf8(font->lfFaceName);
            img->getNativeRenderTarget()->setFont(font->lfHeight, font->lfWidth, face.c_str(),
                                         font->lfEscapement, font->lfOrientation, font->lfWeight,
                                         font->lfItalic != 0, font->lfUnderline != 0, font->lfStrikeOut != 0);
        } else {
#ifdef _WIN32
        HFONT hfont = CreateFontIndirectW(font);
        DeleteObject(SelectObject(img->m_hDC, hfont));
#endif
        }
    }
    CONVERT_IMAGE_END;
}

void getfont(LOGFONTA* font, PCIMAGE pimg)
{
    PCIMAGE img = CONVERT_IMAGE_CONST(pimg);
    if (img && font) {
        if (img->getNativeRenderTarget()) {
            char faceName[128] = {};
            int height = 0;
            int width = 0;
            int escapement = 0;
            int orientation = 0;
            int weight = 0;
            bool italic = false;
            bool underline = false;
            bool strikeOut = false;
            std::memset(font, 0, sizeof(*font));
            img->getNativeRenderTarget()->getFont(
                &height, &width,
                faceName, static_cast<int>(sizeof(faceName)),
                &escapement, &orientation, &weight,
                &italic, &underline, &strikeOut);
            font->lfHeight = static_cast<LONG>(height);
            font->lfWidth = static_cast<LONG>(width);
            font->lfEscapement = static_cast<LONG>(escapement);
            font->lfOrientation = static_cast<LONG>(orientation);
            font->lfWeight = static_cast<LONG>(weight);
            font->lfItalic = static_cast<BYTE>(italic);
            font->lfUnderline = static_cast<BYTE>(underline);
            font->lfStrikeOut = static_cast<BYTE>(strikeOut);
#ifdef _WIN32
            const std::wstring wideFace = utf82w(faceName);
            WideCharToMultiByte(CP_ACP, 0, wideFace.c_str(), -1,
                                font->lfFaceName, LF_FACESIZE, NULL, NULL);
#else
            std::strncpy(font->lfFaceName, faceName, LF_FACESIZE - 1);
#endif
        } else {
#ifdef _WIN32
            HFONT hf = (HFONT)GetCurrentObject(img->m_hDC, OBJ_FONT);
            GetObjectA(hf, sizeof(LOGFONTA), font);
#endif
        }
    }
    CONVERT_IMAGE_END;
}

void getfont(LOGFONTW* font, PCIMAGE pimg)
{
    PCIMAGE img = CONVERT_IMAGE_CONST(pimg);
    if (img && font) {
        if (img->getNativeRenderTarget()) {
            char faceName[128] = {};
            int height = 0;
            int width = 0;
            int escapement = 0;
            int orientation = 0;
            int weight = 0;
            bool italic = false;
            bool underline = false;
            bool strikeOut = false;
            std::memset(font, 0, sizeof(*font));
            img->getNativeRenderTarget()->getFont(
                &height, &width,
                faceName, static_cast<int>(sizeof(faceName)),
                &escapement, &orientation, &weight,
                &italic, &underline, &strikeOut);
            font->lfHeight = static_cast<LONG>(height);
            font->lfWidth = static_cast<LONG>(width);
            font->lfEscapement = static_cast<LONG>(escapement);
            font->lfOrientation = static_cast<LONG>(orientation);
            font->lfWeight = static_cast<LONG>(weight);
            font->lfItalic = static_cast<BYTE>(italic);
            font->lfUnderline = static_cast<BYTE>(underline);
            font->lfStrikeOut = static_cast<BYTE>(strikeOut);
            const std::wstring wideFace = utf82w(faceName);
            const size_t copyLength = std::min(
                wideFace.size(), sizeof(font->lfFaceName) / sizeof(font->lfFaceName[0]) - 1);
            std::copy_n(wideFace.c_str(), copyLength, font->lfFaceName);
            font->lfFaceName[copyLength] = L'\0';
        } else {
#ifdef _WIN32
            HFONT hf = (HFONT)GetCurrentObject(img->m_hDC, OBJ_FONT);
            GetObjectW(hf, sizeof(LOGFONTW), font);
#endif
        }
    }
    CONVERT_IMAGE_END;
}

void EGEAPI ege_drawtext(const char* text, float x, float y, PIMAGE pimg)
{
    PIMAGE img = CONVERT_IMAGE(pimg);
    if (img && img->getNativeRenderTarget()) {
        const std::wstring wideText = mb2w(text);
        img->getNativeRenderTarget()->drawText(x, y, wideText.c_str());
    } else if (img && img->m_hDC) {
#ifdef _WIN32
        int bufferSize = MultiByteToWideChar(getcodepage(), 0, text, -1, NULL, 0);
        if (bufferSize <= 2048) {
            wchar_t* buffer = (wchar_t*)graph_setting.g_t_buff;
            MultiByteToWideChar(getcodepage(), 0, text, -1, buffer, bufferSize);
            ege_drawtext_p(buffer, x, y, img);
        } else {
            const std::wstring& wStr = mb2w(text);
            ege_drawtext_p(wStr.c_str(), x, y, img);
        }
#endif
    }
    CONVERT_IMAGE_END;
}

void EGEAPI ege_drawtext(const wchar_t* text, float x, float y, PIMAGE pimg)
{
    PIMAGE img = CONVERT_IMAGE(pimg);
    if (img && img->getNativeRenderTarget()) {
        img->getNativeRenderTarget()->drawText(x, y, text);
    } else if (img && img->m_hDC) {
        ege_drawtext_p(text, x, y, img);
    }
    CONVERT_IMAGE_END;
}

//------------------------------------------------------------------------------
//                              Static Functions
//------------------------------------------------------------------------------

/* private function */
static unsigned int private_gettextmode(PIMAGE img)
{
#ifdef _WIN32
    UINT fMode = TA_NOUPDATECP; // TA_UPDATECP;
    if (img->m_texttype.horiz == RIGHT_TEXT) {
        fMode |= TA_RIGHT;
    } else if (img->m_texttype.horiz == CENTER_TEXT) {
        fMode |= TA_CENTER;
    } else {
        fMode |= TA_LEFT;
    }
    if (img->m_texttype.vert == BOTTOM_TEXT) {
        fMode |= TA_BOTTOM;
    } else {
        fMode |= TA_TOP;
    }
    return fMode;
#else
    return 0;
#endif
}

static UINT horizontalAlignToDrawTextFormat(int horizontalAlign)
{
#ifdef _WIN32
    UINT format = 0;
    switch (horizontalAlign) {
    case LEFT_TEXT:    format |= DT_LEFT;   break;
    case CENTER_TEXT:  format |= DT_CENTER; break;
    case RIGHT_TEXT:   format |= DT_RIGHT;  break;
    }

    return format;
#else
    return 0;
#endif
}

/* private function */

static Point private_escapementToOffset(int textHeight, int textEscapement)
{
    Point offset(0, 0);
    int escapement = textEscapement % 3600;
    if (escapement != 0) {
        double radian = escapement / 10.0 * PI / 180.0;
        offset.x = (int)round(-textHeight * sin(radian) / 2.0);
        offset.y = (int)round(-textHeight * cos(radian) / 2.0);
    } else {
        offset.y = (int)round(-textHeight / 2.0);
    }

    return offset;
}

static void private_textOutAtCurPos(PIMAGE img, const wchar_t* text)
{
    if (img->getNativeRenderTarget()) {
        img->getNativeRenderTarget()->drawText((float)img->getNativeRenderTarget()->getCurrentX(),
                                      (float)img->getNativeRenderTarget()->getCurrentY(), text);
        return;
    }
#ifdef _WIN32
    SetTextAlign(img->m_hDC, TA_UPDATECP | private_gettextmode(img));

    if (text) {
        Point offset(0, 0);

        if (img->m_texttype.vert == CENTER_TEXT) {
            LOGFONTW font;
            getfont(&font, img);
            offset = private_escapementToOffset(textheight(text, img), font.lfEscapement);
        }

        if ((offset.x != 0) || (offset.y != 0)) {
            POINT curPos;
            GetCurrentPositionEx(img->m_hDC, &curPos);
            MoveToEx(img->m_hDC, curPos.x + offset.x, curPos.y + offset.y, NULL);

            TextOutW(img->m_hDC, 0, 0, text, (int)lstrlenW(text));

            GetCurrentPositionEx(img->m_hDC, &curPos);
            MoveToEx(img->m_hDC, curPos.x - offset.x, curPos.y - offset.y, NULL);
        } else {
            TextOutW(img->m_hDC, 0, 0, text, (int)lstrlenW(text));
        }
    }
#endif
}

static void private_textout(PIMAGE img, const wchar_t* text, int x, int y)
{
    if (img->getNativeRenderTarget()) {
        img->getNativeRenderTarget()->drawText((float)x, (float)y, text);
        return;
    }
#ifdef _WIN32
    SetTextAlign(img->m_hDC, private_gettextmode(img));

    if (text) {
        Point offset(0, 0);

        if (img->m_texttype.vert == CENTER_TEXT) {
            LOGFONTW font;
            getfont(&font, img);
            offset = private_escapementToOffset(textheight(text, img), font.lfEscapement);
        }

        TextOutW(img->m_hDC, x + offset.x, y + offset.y, text, (int)lstrlenW(text));
    }
#endif
}

// TODO: 错误处理
static void ege_drawtext_p(const wchar_t* textstring, float x, float y, PIMAGE img)
{
#ifdef EGE_GDIPLUS
    using namespace Gdiplus;
    Gdiplus::Graphics* graphics = img->getGraphics();

    HFONT hf = (HFONT)GetCurrentObject(img->m_hDC, OBJ_FONT);
    LOGFONTW lf;
    GetObjectW(hf, sizeof(LOGFONTW), &lf);
    if (wcscmp(lf.lfFaceName, L"System") == 0) {
        hf = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    }

    Gdiplus::Font font(img->m_hDC, hf);

    // if (!font.IsAvailable()) {
    // 	fprintf(stderr, "!font.IsAvailable(), hf: %p\n", hf);
    // }
    Gdiplus::PointF origin(x, y);
    Gdiplus::SolidBrush brush(img->m_textcolor);

    Gdiplus::StringFormat* format = Gdiplus::StringFormat::GenericTypographic()->Clone();

    switch (img->m_texttype.horiz) {
        case LEFT_TEXT:   format->SetAlignment(Gdiplus::StringAlignmentNear);             break;
        case CENTER_TEXT: format->SetAlignment(Gdiplus::StringAlignmentCenter);           break;
        case RIGHT_TEXT:  format->SetAlignment(Gdiplus::StringAlignmentFar);              break;
        default:                                                                          break;
    }

    // 水平居中对齐和右对齐不能忽略末尾空格
    if (img->m_texttype.horiz != LEFT_TEXT) {
        format->SetFormatFlags(format->GetFormatFlags() | Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
    }
    
    switch (img->m_texttype.vert) {
        case TOP_TEXT:    format->SetLineAlignment(Gdiplus::StringAlignmentNear);         break;
        case CENTER_TEXT: format->SetLineAlignment(Gdiplus::StringAlignmentCenter);       break;
        case BOTTOM_TEXT: format->SetLineAlignment(Gdiplus::StringAlignmentFar);          break;
        default:                                                                          break;
    }

    float xScale = 1.0f, angle = 0.0f;

    if (lf.lfWidth != 0) {
        LONG fixedWidth = lf.lfWidth;
        float tmp;
        float textCurrentWidth;
        measuretext(textstring, &textCurrentWidth, &tmp, img);
        lf.lfWidth = 0;
        setfont(&lf, img);
        float textNormalWidth;
        measuretext(textstring, &textNormalWidth, &tmp, img);
        lf.lfWidth = fixedWidth;
        setfont(&lf, img);

        if ((int)textCurrentWidth != (int)textNormalWidth && ((int)textCurrentWidth != 0) && ((int)textNormalWidth != 0)) {
            xScale = textCurrentWidth / textNormalWidth;
        }
    }

    if (lf.lfEscapement % 3600 != 0) {
        angle = (float)(-lf.lfEscapement / 10.0);
    }

    if ((xScale != 1.0) || (angle != 0.0f)) {
        Gdiplus::Matrix oldTransformMatrix;
        graphics->GetTransform(&oldTransformMatrix);
        graphics->TranslateTransform(origin.X, origin.Y);

        if (angle != 0.0f) {
            graphics->RotateTransform(angle);
        }

        if (xScale != 1.0f) {
            graphics->ScaleTransform(xScale, 1.0f);
        }

        graphics->DrawString(textstring, -1, &font, Gdiplus::PointF(0, 0), format, &brush);
        graphics->SetTransform(&oldTransformMatrix);
    } else {
        graphics->DrawString(textstring, -1, &font, origin, format, &brush);
    }

    delete format;
#endif
}

} // namespace ege
