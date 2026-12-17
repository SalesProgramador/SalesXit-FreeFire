#include "ui/menu.h"
#include <cstdio>
#include <algorithm>

static bool pressed(int vk, bool& prev) {
    bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
    bool fire = down && !prev;
    prev = down;
    return fire;
}

void Menu::drawBox(HDC hdc, int x, int y, int w, int h, COLORREF fill, COLORREF border) {
    HBRUSH b = CreateSolidBrush(fill);
    RECT r{ x, y, x + w, y + h };
    FillRect(hdc, &r, b);
    DeleteObject(b);
    HPEN p = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ op = SelectObject(hdc, p);
    HGDIOBJ ob = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));
    Rectangle(hdc, x, y, x + w, y + h);
    SelectObject(hdc, ob);
    SelectObject(hdc, op);
    DeleteObject(p);
}

void Menu::drawTextLine(HDC hdc, int x, int y, const std::string& text, COLORREF color, bool) {
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);
    TextOutA(hdc, x, y, text.c_str(), (int)text.size());
}

void Menu::drawToggle(HDC hdc, int x, int y, int w, int idx, const std::string& label, bool value, bool selected) {
    if (selected) {
        drawBox(hdc, x - 6, y - 2, w - 8, 20, RGB(45, 28, 18), RGB(255, 120, 40));
    }
    drawTextLine(hdc, x, y, label, selected ? RGB(255, 245, 235) : RGB(210, 210, 220));
    std::string v = value ? "[ON]" : "[OFF]";
    COLORREF vc = value ? RGB(90, 255, 140) : RGB(255, 90, 90);
    drawTextLine(hdc, x + w - 80, y, v, vc);
}

void Menu::handleInput(AppConfig& cfg, bool& requestSave) {
    requestSave = false;
    if (pressed(cfg.menuKey, prevInsert_)) toggle();
    if (pressed(VK_F5, prevSave_)) requestSave = true;
    if (!open_) return;

    // Lista de itens (ordem fixa)
    const int itemCount = 17;
    if (pressed(VK_UP, prevUp_))    { selected_--; if (selected_ < 0) selected_ = itemCount - 1; }
    if (pressed(VK_DOWN, prevDown_)){ selected_++; if (selected_ >= itemCount) selected_ = 0; }

    bool left = pressed(VK_LEFT, prevLeft_);
    bool right = pressed(VK_RIGHT, prevRight_);
    bool enter = pressed(VK_RETURN, prevEnter_) || pressed(VK_SPACE, prevEnter_);
    if (!(left || right || enter)) return;

    auto toggleBool = [&](bool& v){ v = !v; };
    auto adjFloat = [&](float& v, float step, float mn, float mx){ v = std::clamp(v + (right||enter ? step : -step), mn, mx); };
    auto adjInt = [&](int& v, int step, int mn, int mx){ v = std::clamp(v + (right||enter ? step : -step), mn, mx); };

    switch (selected_) {
        case 0: if (enter) toggleBool(cfg.aimbot.enabled); break;
        case 1: if (enter) toggleBool(cfg.aimbot.showFov); break;
        case 2: adjFloat(cfg.aimbot.fov, 10.f, 20.f, 600.f); break;
        case 3: adjFloat(cfg.aimbot.smooth, 0.5f, 1.f, 30.f); break;
        case 4: adjInt(cfg.aimbot.bone, 1, 0, 2); break;
        case 5: if (enter) toggleBool(cfg.aimbot.teamCheck); break;
        case 6: if (enter) toggleBool(cfg.aimbot.knockCheck); break;
        case 7: if (enter) toggleBool(cfg.aimbot.aimLock); break;
        case 8: if (enter) toggleBool(cfg.esp.enabled); break;
        case 9: if (enter) toggleBool(cfg.esp.box); break;
        case 10: if (enter) toggleBool(cfg.esp.line); break;
        case 11: if (enter) toggleBool(cfg.esp.name); break;
        case 12: if (enter) toggleBool(cfg.esp.health); break;
        case 13: if (enter) toggleBool(cfg.esp.distance); break;
        case 14: adjFloat(cfg.esp.maxDistance, 25.f, 50.f, 600.f); break;
        case 15: if (enter) toggleBool(cfg.misc.noRecoil); break;
        case 16: if (enter) toggleBool(cfg.misc.crosshair); break;
        default: break;
    }
}

void Menu::render(HDC hdc, int screenW, int screenH, const AppConfig& cfg, bool attached, const std::string& status, int fps) {
    // Watermark sempre visível
    if (cfg.misc.watermark) {
        drawBox(hdc, 16, 16, 260, 28, RGB(18, 18, 22), RGB(255, 110, 40));
        char buf[128];
        snprintf(buf, sizeof(buf), "SalesXit | %s | FPS %d", attached ? "ATTACHED" : "WAITING", fps);
        drawTextLine(hdc, 24, 22, buf, RGB(255, 200, 150));
    }

    // Crosshair
    if (cfg.misc.crosshair) {
        int cx = screenW / 2, cy = screenH / 2;
        HPEN pen = CreatePen(PS_SOLID, 1, RGB(255, 90, 60));
        HGDIOBJ op = SelectObject(hdc, pen);
        MoveToEx(hdc, cx - 8, cy, nullptr); LineTo(hdc, cx + 9, cy);
        MoveToEx(hdc, cx, cy - 8, nullptr); LineTo(hdc, cx, cy + 9);
        SelectObject(hdc, op); DeleteObject(pen);
    }

    if (!open_) {
        drawTextLine(hdc, 18, 50, "INSERT: menu  |  F5: salvar config", RGB(180, 180, 190));
        drawTextLine(hdc, 18, 66, status, attached ? RGB(120, 255, 160) : RGB(255, 180, 100));
        return;
    }

    int x = 20, y = 60, w = 360, h = 520;
    drawBox(hdc, x, y, w, h, RGB(16, 18, 24), RGB(255, 110, 40));
    drawBox(hdc, x, y, w, 34, RGB(28, 20, 18), RGB(255, 110, 40));
    drawTextLine(hdc, x + 12, y + 9, "SALES XIT - Free Fire External", RGB(255, 170, 90));
    drawTextLine(hdc, x + 12, y + 42, status, attached ? RGB(120, 255, 160) : RGB(255, 180, 100));

    int rowY = y + 72;
    int lineH = 24;
    int i = 0;
    auto row = [&](const std::string& label, bool val) {
        drawToggle(hdc, x + 16, rowY, w, i, label, val, selected_ == i);
        rowY += lineH; i++;
    };
    auto rowVal = [&](const std::string& label, const std::string& val) {
        if (selected_ == i) drawBox(hdc, x + 10, rowY - 2, w - 20, 20, RGB(45, 28, 18), RGB(255, 120, 40));
        drawTextLine(hdc, x + 16, rowY, label, selected_ == i ? RGB(255,245,235) : RGB(210,210,220));
        drawTextLine(hdc, x + w - 100, rowY, val, RGB(255, 180, 120));
        rowY += lineH; i++;
    };

    drawTextLine(hdc, x + 16, rowY, "[ AIMBOT ]", RGB(255, 120, 60)); rowY += 20;
    row("Aimbot Enabled", cfg.aimbot.enabled);
    row("Show FOV", cfg.aimbot.showFov);
    { char b[32]; snprintf(b, sizeof(b), "%.0f", cfg.aimbot.fov); rowVal("FOV", b); }
    { char b[32]; snprintf(b, sizeof(b), "%.1f", cfg.aimbot.smooth); rowVal("Smooth", b); }
    { const char* bones[] = {"Head","Neck","Chest"}; rowVal("Bone", bones[std::clamp(cfg.aimbot.bone,0,2)]); }
    row("Team Check", cfg.aimbot.teamCheck);
    row("Knock Check", cfg.aimbot.knockCheck);
    row("Aim Lock (no key)", cfg.aimbot.aimLock);

    rowY += 6;
    drawTextLine(hdc, x + 16, rowY, "[ ESP ]", RGB(255, 120, 60)); rowY += 20;
    row("ESP Enabled", cfg.esp.enabled);
    row("Box", cfg.esp.box);
    row("Line", cfg.esp.line);
    row("Name", cfg.esp.name);
    row("Health Bar", cfg.esp.health);
    row("Distance", cfg.esp.distance);
    { char b[32]; snprintf(b, sizeof(b), "%.0fm", cfg.esp.maxDistance); rowVal("Max Distance", b); }

    rowY += 6;
    drawTextLine(hdc, x + 16, rowY, "[ MISC ]", RGB(255, 120, 60)); rowY += 20;
    row("No Recoil (patch)", cfg.misc.noRecoil);
    row("Crosshair", cfg.misc.crosshair);

    drawTextLine(hdc, x + 12, y + h - 44, "UP/DOWN navegar | ENTER toggle | LEFT/RIGHT ajustar", RGB(150,150,160));
    drawTextLine(hdc, x + 12, y + h - 26, "INSERT menu | F5 salvar config | END sair", RGB(150,150,160));
}
