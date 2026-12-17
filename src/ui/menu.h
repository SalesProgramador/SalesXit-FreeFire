#pragma once
#include "utils/config.h"
#include <windows.h>
#include <string>

class Menu {
public:
    void render(HDC hdc, int screenW, int screenH, const AppConfig& cfg, bool attached, const std::string& status, int fps);
    void handleInput(AppConfig& cfg, bool& requestSave);
    bool isOpen() const { return open_; }
    void toggle() { open_ = !open_; }

private:
    void drawBox(HDC hdc, int x, int y, int w, int h, COLORREF fill, COLORREF border);
    void drawTextLine(HDC hdc, int x, int y, const std::string& text, COLORREF color, bool bold=false);
    void drawToggle(HDC hdc, int x, int y, int w, int idx, const std::string& label, bool value, bool selected);

    bool open_ = true;
    int selected_ = 0;
    int scroll_ = 0;
    bool prevUp_ = false;
    bool prevDown_ = false;
    bool prevLeft_ = false;
    bool prevRight_ = false;
    bool prevEnter_ = false;
    bool prevInsert_ = false;
    bool prevSave_ = false;
};
