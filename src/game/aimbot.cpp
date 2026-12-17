#include "game/aimbot.h"
#include <windows.h>
#include <cmath>
#include <limits>

static bool keyDown(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

void Aimbot::run(const WorldContext& ctx, const std::vector<Entity>& entities, const Entity& local, const AimbotConfig& cfg) {
    targetIndex_ = -1;
    if (!cfg.enabled) return;

    // só mira quando a tecla estiver pressionada (ou aimLock)
    if (!cfg.aimLock && !keyDown(cfg.key)) return;

    Vec2 center{ ctx.screenW * 0.5f, ctx.screenH * 0.5f };
    float bestDist = cfg.fov;
    Vec2 bestTarget{};
    bool found = false;

    for (size_t i = 0; i < entities.size(); ++i) {
        const auto& e = entities[i];
        if (!e.isValid()) continue;
        if (cfg.knockCheck && e.knocked) continue;
        if (cfg.teamCheck && local.address && e.team == local.team && e.team != 0) continue;
        if (e.distance > 300.f) continue;

        Vec3 aimPos = e.head;
        // bone selection simples
        if (cfg.bone == 2) { // chest (aprox entre head e feet)
            aimPos = e.position;
            aimPos.y = e.position.y + (e.head.y - e.position.y) * 0.65f;
        } else if (cfg.bone == 1) { // neck
            aimPos = e.head;
            aimPos.y -= 0.08f;
        }

        Vec2 screen;
        if (!worldToScreen(aimPos, screen, ctx.viewMatrix, ctx.screenW, ctx.screenH)) continue;

        float dx = screen.x - center.x;
        float dy = screen.y - center.y;
        float dist = std::sqrt(dx*dx + dy*dy);
        if (dist < bestDist) {
            bestDist = dist;
            bestTarget = screen;
            targetIndex_ = (int)i;
            found = true;
        }
    }

    if (!found) return;

    float dx = bestTarget.x - center.x;
    float dy = bestTarget.y - center.y;

    // smoothing: quanto maior, mais suave (menos "snap")
    float smooth = cfg.smooth;
    if (smooth < 1.f) smooth = 1.f;
    float moveX = dx / smooth;
    float moveY = dy / smooth;

    // deadzone pequena pra evitar jitter
    if (std::fabs(moveX) < 0.2f && std::fabs(moveY) < 0.2f) return;

    INPUT input{};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;
    input.mi.dx = static_cast<LONG>(moveX);
    input.mi.dy = static_cast<LONG>(moveY);
    SendInput(1, &input, sizeof(INPUT));
}
