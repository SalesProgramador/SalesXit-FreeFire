#pragma once
#include <windows.h>
#include <string>

class Overlay {
public:
    bool create(int width, int height, const std::wstring& title = L"SalesXit Overlay");
    void destroy();
    bool processMessages();
    void beginPaintFrame();
    void endPaintFrame();
    void clear(COLORREF color = RGB(0,0,0));

    HDC hdc() const { return memDC_; }
    HWND hwnd() const { return hwnd_; }
    int width() const { return width_; }
    int height() const { return height_; }
    bool ready() const { return hwnd_ != nullptr; }

private:
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    HWND hwnd_ = nullptr;
    HDC memDC_ = nullptr;
    HBITMAP bmp_ = nullptr;
    HBITMAP oldBmp_ = nullptr;
    int width_ = 0;
    int height_ = 0;
};
