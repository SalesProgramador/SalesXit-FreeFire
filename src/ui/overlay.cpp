#include "ui/overlay.h"

LRESULT CALLBACK Overlay::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            return 0;
        }
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

bool Overlay::create(int width, int height, const std::wstring& title) {
    width_ = width;
    height_ = height;

    HINSTANCE hInst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = Overlay::WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"SalesXitOverlayClass";
    RegisterClassExW(&wc);

    DWORD exStyle = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
    DWORD style = WS_POPUP;
    hwnd_ = CreateWindowExW(exStyle, wc.lpszClassName, title.c_str(), style,
        0, 0, width_, height_, nullptr, nullptr, hInst, nullptr);
    if (!hwnd_) return false;

    // Color key preto = transparente
    SetLayeredWindowAttributes(hwnd_, RGB(0,0,0), 255, LWA_COLORKEY);
    ShowWindow(hwnd_, SW_SHOW);
    UpdateWindow(hwnd_);

    HDC screen = GetDC(hwnd_);
    memDC_ = CreateCompatibleDC(screen);
    bmp_ = CreateCompatibleBitmap(screen, width_, height_);
    oldBmp_ = (HBITMAP)SelectObject(memDC_, bmp_);
    ReleaseDC(hwnd_, screen);

    // Fonte padrão
    HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    SelectObject(memDC_, font);
    SetBkMode(memDC_, TRANSPARENT);
    return true;
}

void Overlay::destroy() {
    if (memDC_) {
        SelectObject(memDC_, oldBmp_);
        DeleteObject(bmp_);
        DeleteDC(memDC_);
        memDC_ = nullptr;
    }
    if (hwnd_) {
        DestroyWindow(hwnd_);
        hwnd_ = nullptr;
    }
}

bool Overlay::processMessages() {
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) return false;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return hwnd_ != nullptr;
}

void Overlay::clear(COLORREF color) {
    if (!memDC_) return;
    RECT r{0, 0, width_, height_};
    HBRUSH b = CreateSolidBrush(color);
    FillRect(memDC_, &r, b);
    DeleteObject(b);
}

void Overlay::beginPaintFrame() {
    clear(RGB(0,0,0));
}

void Overlay::endPaintFrame() {
    if (!hwnd_ || !memDC_) return;
    HDC screen = GetDC(hwnd_);
    BitBlt(screen, 0, 0, width_, height_, memDC_, 0, 0, SRCCOPY);
    ReleaseDC(hwnd_, screen);
}
