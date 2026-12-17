#include "game/esp.h"
#include <algorithm>
#include <string>
#include <cstdio>

static void drawLine(HDC hdc, int x1, int y1, int x2, int y2, COLORREF color, int width=1) {
    HPEN pen = CreatePen(PS_SOLID, width, color);
    HGDIOBJ old = SelectObject(hdc, pen);
    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);
    SelectObject(hdc, old);
    DeleteObject(pen);
}

static void drawRect(HDC hdc, int x, int y, int w, int h, COLORREF color, int width=1) {
    HPEN pen = CreatePen(PS_SOLID, width, color);
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));
    Rectangle(hdc, x, y, x + w, y + h);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

static void drawFilledRect(HDC hdc, int x, int y, int w, int h, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    RECT r{ x, y, x + w, y + h };
    FillRect(hdc, &r, brush);
    DeleteObject(brush);
}

static void drawTextLine(HDC hdc, int x, int y, const std::string& text, COLORREF color) {
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);
    TextOutA(hdc, x, y, text.c_str(), (int)text.size());
}

static COLORREF healthColor(float hp, float maxHp) {
    float t = (maxHp > 0) ? (hp / maxHp) : 0.f;
    t = std::clamp(t, 0.f, 1.f);
    // verde -> amarelo -> vermelho
    if (t > 0.5f) {
        float k = (t - 0.5f) * 2.f;
        return RGB((int)(255 * (1.f - k)), 220, 60);
    } else {
        float k = t * 2.f;
        return RGB(255, (int)(220 * k), 60);
    }
}

void Esp::draw(HDC hdc, const WorldContext& ctx, const std::vector<Entity>& entities, const Entity& local, const EspConfig& cfg, int aimTargetIndex) {
    if (!cfg.enabled) return;

    for (size_t i = 0; i < entities.size(); ++i) {
        const auto& e = entities[i];
        if (!e.isValid()) continue;
        if (e.distance > cfg.maxDistance) continue;
        if (local.address && e.team == local.team && e.team != 0) continue;

        Vec2 head, feet;
        Vec3 feetPos = e.position;
        Vec3 headPos = e.head;
        // garante head acima
        if (headPos.y < feetPos.y + 0.2f) headPos.y = feetPos.y + 1.6f;

        if (!worldToScreen(headPos, head, ctx.viewMatrix, ctx.screenW, ctx.screenH)) continue;
        if (!worldToScreen(feetPos, feet, ctx.viewMatrix, ctx.screenW, ctx.screenH)) continue;

        float height = std::fabs(feet.y - head.y);
        if (height < 8.f || height > ctx.screenH * 1.5f) continue;
        float width = height * 0.45f;
        int left = (int)(head.x - width / 2.f);
        int top = (int)(head.y - height * 0.08f);
        int boxH = (int)(height * 1.12f);

        bool isTarget = ((int)i == aimTargetIndex);
        COLORREF mainColor = isTarget ? RGB(255, 60, 90) : RGB(255, 140, 40);
        COLORREF lineColor = isTarget ? RGB(255, 70, 100) : RGB(255, 180, 80);

        if (cfg.box) {
            // sombra
            drawRect(hdc, left - 1, top - 1, (int)width + 2, boxH + 2, RGB(0, 0, 0), 1);
            drawRect(hdc, left, top, (int)width, boxH, mainColor, 1);
        }

        if (cfg.line) {
            drawLine(hdc, ctx.screenW / 2, ctx.screenH, (int)(left + width / 2), top + boxH, lineColor, 1);
        }

        if (cfg.health) {
            float maxHp = e.maxHealth > 0 ? e.maxHealth : 100.f;
            float ratio = std::clamp(e.health / maxHp, 0.f, 1.f);
            int barH = boxH;
            int fill = (int)(barH * ratio);
            int bx = left - 6;
            drawFilledRect(hdc, bx - 1, top - 1, 5, barH + 2, RGB(20, 20, 20));
            drawFilledRect(hdc, bx, top + (barH - fill), 3, fill, healthColor(e.health, maxHp));
        }

        int textY = top - 16;
        if (cfg.name) {
            drawTextLine(hdc, left, textY, e.name, RGB(240, 240, 245));
            textY += 14;
        }
        if (cfg.distance) {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.0fm", e.distance);
            drawTextLine(hdc, left, top + boxH + 2, buf, RGB(210, 210, 220));
        }
        if (e.knocked) {
            drawTextLine(hdc, left, top + (boxH/2) - 7, "KNOCK", RGB(255, 90, 90));
        }
    }
}
