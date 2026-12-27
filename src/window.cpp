#include "ege_head.h"
#include "ege_common.h"

#include "window.h"

#include <algorithm>
#include <cstring>
#include <memory>
#include <new>

#if defined(EGE_BACKEND_COREGRAPHICS)
#include "backend/macos/MacWindow.h"
#elif defined(EGE_BACKEND_CAIRO)
#include "backend/linux/LinuxWindow.h"
#endif

#define STYLE_NORMAL  (WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN)

namespace ege
{

// -----------------------------------------------------------------------------

static HWND    g_attach_hwnd     = 0;
// -----------------------------------------------------------------------------

void setcaption(const char* caption)
{
    const std::wstring& new_caption = mb2w(caption);
    setcaption(new_caption.c_str());
}

void setcaption(const wchar_t* caption)
{
    struct _graph_setting* pg = &graph_setting;
#ifdef _WIN32
    if (pg->getNativeWindow() != NULL) {
        const std::string utf8Caption = w2utf8(caption);
        pg->getNativeWindow()->setTitle(utf8Caption.c_str());
    } else if (pg->init_sem.acquirable()) {
        ::SetWindowTextW(getHWnd(), caption);
        ::UpdateWindow(getHWnd()); // for vc6
    }
#else
    if (pg->getNativeWindow() != NULL) {
        const std::string utf8Caption = w2utf8(caption);
        pg->getNativeWindow()->setTitle(utf8Caption.c_str());
    }
#endif

    pg->window_caption = caption;
}

void seticon(int icon_id)
{
    struct _graph_setting* pg = &graph_setting;
#ifdef _WIN32
    HICON hIcon = NULL;
    HINSTANCE instance = GetModuleHandle(NULL);

    if (icon_id == 0) {
        hIcon = ::LoadIconW(NULL, (LPCWSTR)IDI_APPLICATION);
    } else {
        hIcon = ::LoadIconW(instance, MAKEINTRESOURCEW(icon_id));
    }
    if (hIcon) {
        pg->window_hicon = hIcon;
        if (pg->getNativeWindow() == NULL && pg->init_sem.acquirable()) {
#ifdef _WIN64
            ::SetClassLongPtrW(getHWnd(), GCLP_HICON, (LONG_PTR)hIcon);
#else
            ::SetClassLongW(getHWnd(), GCL_HICON, (LONG)hIcon);
#endif
        }
    }
#endif
}

void showwindow()
{
    struct _graph_setting* pg = &graph_setting;

    bool showLogo = false;

    PIMAGE background = NULL;
    color_t bkColor = getbkcolor();

    if (pg->first_show) {
        pg->first_show = false;

        int initmode = getinitmode();
        if ((initmode & INIT_WITHLOGO) && (initmode & INIT_HIDE)) {
            showLogo = true;
        }
    }

    if (showLogo) {
        background = newimage();
        getimage(background, 0, 0, getwidth(), getheight());
        setbkcolor_f(EGERGB(0, 0, 0));
        cleardevice();
    }

#ifdef _WIN32
    if (pg->getNativeWindow() != NULL) {
        pg->getNativeWindow()->show();
    } else {
        ShowWindow(pg->hwnd, SW_SHOWNORMAL);
        BringWindowToTop(pg->hwnd);
        SetForegroundWindow(pg->hwnd);
    }
#else
    if (pg->getNativeWindow() != NULL) {
        pg->getNativeWindow()->show();
    }
#endif

    if (showLogo) {
        bool isRenderManual = pg->lock_window;

        logoscene();

        setbkcolor_f(bkColor);

        if (background != NULL) {
            putimage(0, 0, background);
            flushwindow();
            delimage(background);
        }

        if (!isRenderManual) {
            setrendermode(RENDER_AUTO);
        }
    }
}

void hidewindow()
{
    struct _graph_setting* pg = &graph_setting;
#ifdef _WIN32
    if (pg->getNativeWindow() != NULL) {
        pg->getNativeWindow()->hide();
    } else {
        ShowWindow(pg->hwnd, SW_HIDE);
    }
#else
    if (pg->getNativeWindow() != NULL) {
        pg->getNativeWindow()->hide();
    }
#endif
}

void movewindow(int x, int y, bool redraw)
{
#ifdef _WIN32
    _graph_setting* pg = &graph_setting;
    if (pg->getNativeWindow() != NULL) {
        (void)redraw;
        pg->getNativeWindow()->setPosition(x, y);
    } else {
        ::MoveWindow(getHWnd(), x, y, getwidth(), getheight(), redraw);
    }
#else
    (void)redraw;
    _graph_setting* pg = &graph_setting;
    if (pg->getNativeWindow() != NULL) {
        pg->getNativeWindow()->setPosition(x, y);
    }
#endif
}

void flushwindow()
{
    if (!isinitialized())
        return;
    struct _graph_setting* pg = &graph_setting;
    pg->skip_timer_mark = true;
    swapbuffers();
    pg->skip_timer_mark = false;
}

HWND getParentWindow()
{
    return g_attach_hwnd;
}

void getParentSize(int* width, int* height)
{
#ifdef _WIN32
    RECT rect;
    if (g_attach_hwnd) {
        GetClientRect(g_attach_hwnd, &rect);
    } else {
        GetWindowRect(GetDesktopWindow(), &rect);
    }

    *width  = rect.right - rect.left;
    *height = rect.bottom - rect.top;
#elif defined(EGE_BACKEND_COREGRAPHICS)
    if (!backend::MacWindow::primaryScreenSize(width, height)) {
        *width = 640;
        *height = 480;
    }
#elif defined(EGE_BACKEND_CAIRO)
    if (!backend::LinuxWindow::primaryScreenSize(width, height)) {
        *width = 640;
        *height = 480;
    }
#else
    *width = 640;
    *height = 480;
#endif
}

#ifndef _WIN32
// Native window-manager resizing should not erase artwork when an application
// only redraws in response to input. Leave explicit resizewindow() semantics
// unchanged: it still clears the resized drawing pages.
static void resizeNativePage(IMAGE* page, int width, int height, bool preservePixels)
{
    if (!preservePixels) {
        resize(page, width, height);
        return;
    }
    const int oldWidth = page->getwidth();
    const int copyWidth = std::min(oldWidth, width);
    const int copyHeight = std::min(page->getheight(), height);
    const color_t* oldPixels = static_cast<const IMAGE*>(page)->getbuffer();
    if (!oldPixels || copyWidth <= 0 || copyHeight <= 0) {
        resize(page, width, height);
        return;
    }
    // Keep the old page valid if the temporary allocation or resize fails.
    const std::size_t count = static_cast<std::size_t>(copyWidth) * copyHeight;
    std::unique_ptr<color_t[]> pixels(new (std::nothrow) color_t[count]);
    if (!pixels) return;
    for (int y = 0; y < copyHeight; ++y) {
        std::memcpy(pixels.get() + static_cast<std::size_t>(y) * copyWidth,
            oldPixels + static_cast<std::size_t>(y) * oldWidth,
            static_cast<std::size_t>(copyWidth) * sizeof(color_t));
    }
    if (resize(page, width, height) != grOk) return;
    color_t* newPixels = page->getbuffer_for_write(0, 0, copyWidth, copyHeight);
    if (!newPixels) return;
    for (int y = 0; y < copyHeight; ++y) {
        std::memcpy(newPixels + static_cast<std::size_t>(y) * width,
            pixels.get() + static_cast<std::size_t>(y) * copyWidth,
            static_cast<std::size_t>(copyWidth) * sizeof(color_t));
    }
}

void resize_window_surface(int width, int height, bool preservePixels)
{
    if (width <= 0 || height <= 0) {
        return;
    }

    _graph_setting* pg = &graph_setting;
    setmode(TRUECOLORSIZE, width | (height << 16));
    for (int i = 0; i < BITMAP_PAGE_SIZE; ++i) {
        if (pg->img_page[i] != NULL &&
            (pg->img_page[i]->getwidth() != width || pg->img_page[i]->getheight() != height)) {
            resizeNativePage(pg->img_page[i], width, height, preservePixels);
        }
    }

    if (preservePixels) pg->update_mark_count--;
    pg->base_w = width;
    pg->base_h = height;
}
#endif

void EGEAPI resizewindow(int width, int height)
{
    int parentW, parentH;
    getParentSize(&parentW, &parentH);

    if (width <= 0) {
        width = parentW;
    }
    if (height <= 0) {
        height = parentH;
    }

    _graph_setting* pg = &graph_setting;
#ifdef _WIN32
    if (width == getwidth() && height == getheight()) {
        return;
    }

    setmode(TRUECOLORSIZE, width | (height << 16));
    for (int i = 0; i < BITMAP_PAGE_SIZE; ++i) {
        if (pg->img_page[i] != NULL) {
            resize(pg->img_page[i], width, height);
        }
    }

    pg->base_x = 0;
    pg->base_y = 0;
    pg->base_w = width;
    pg->base_h = height;
#else
    resize_window_surface(width, height);

    if (pg->getNativeWindow() != NULL) {
        pg->getNativeWindow()->setSize(width, height);
    }
#endif
	
	pg->update_mark_count--;// 若resizewindow后没有任何绘图，也应更新窗口
}

int attachHWND(HWND hWnd)
{
#ifdef _WIN32
    g_attach_hwnd = hWnd;
    return 0;
#else
    (void)hWnd;
    return grError;
#endif
}

HWND createWindow(HWND parentWindow, const wchar_t* caption, DWORD style, DWORD exstyle, POINT pos, SIZE size)
{
    HWND window = NULL;
#ifdef _WIN32
    window = CreateWindowExW(exstyle, EGE_WNDCLSNAME_W, caption, style & ~WS_VISIBLE,
            pos.x, pos.y, size.cx,size.cy, parentWindow, NULL, getHInstance(), NULL);
#endif

    return window;
}

ATOM register_classW(struct _graph_setting* pg, HINSTANCE hInstance)
{
#ifdef _WIN32
    WNDCLASSEXW wcex = {0};

    wcex.cbSize = sizeof(wcex);

    wcex.style         = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    wcex.lpfnWndProc   = (WNDPROC)getProcfunc();
    wcex.cbClsExtra    = 0;
    wcex.cbWndExtra    = 0;
    wcex.hInstance     = hInstance;
    wcex.hIcon         = pg->window_hicon;
    wcex.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = EGE_WNDCLSNAME_W;

    return RegisterClassExW(&wcex);
#else
    return 0;
#endif
}

} // namespace ege
