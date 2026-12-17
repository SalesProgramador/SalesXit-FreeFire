#include <windows.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdio>

#include "core/process.h"
#include "core/memory.h"
#include "core/offsets.h"
#include "game/entity.h"
#include "game/aimbot.h"
#include "game/esp.h"
#include "game/features.h"
#include "ui/overlay.h"
#include "ui/menu.h"
#include "utils/config.h"
#include "utils/logger.h"

static bool isKeyDown(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

static std::string resolveConfigPath() {
    // tenta ao lado do exe, senão no cwd
    char exePath[MAX_PATH] = {};
    GetModuleFileNameA(nullptr, exePath, MAX_PATH);
    std::string p = exePath;
    size_t pos = p.find_last_of("\\/");
    std::string dir = (pos == std::string::npos) ? "." : p.substr(0, pos);
    return dir + "\\config.json";
}

int main() {
    SetConsoleTitleA("SalesXit - Free Fire External");
    Logger::open("salesxit.log");
    LOGI("=== SalesXit starting ===");

    std::string cfgPath = resolveConfigPath();
    AppConfig cfg = Config::load(cfgPath);
    LOGI("Config path: " + cfgPath);

    Process proc;
    Memory mem;
    EntityManager entities;
    Aimbot aimbot;
    Esp esp;
    Features features;
    Menu menu;
    Overlay overlay;

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    if (!overlay.create(screenW, screenH, L"SalesXit Overlay")) {
        LOGE("Failed to create overlay window.");
        std::cerr << "Falha ao criar overlay. Execute como administrador.\n";
        return 1;
    }
    LOGI("Overlay created " + std::to_string(screenW) + "x" + std::to_string(screenH));

    std::string status = "Aguardando Free Fire / emulador...";
    bool running = true;
    bool attached = false;
    DWORD lastAttachTry = 0;
    DWORD lastFeatureTick = 0;
    int fps = 0;
    int frameCount = 0;
    DWORD fpsTimer = GetTickCount();

    LOGI("Hotkeys: INSERT menu | END exit | F5 save config | RMB aim");

    while (running) {
        if (!overlay.processMessages()) break;
        if (isKeyDown(VK_END)) { running = false; break; }

        bool requestSave = false;
        menu.handleInput(cfg, requestSave);
        if (requestSave) {
            if (Config::save(cfg, cfgPath)) { LOGI("Config saved."); status = "Config salva em " + cfgPath; }
            else { LOGW("Failed to save config."); }
        }

        DWORD now = GetTickCount();

        // (Re)attach
        if (!attached || !proc.isRunning()) {
            if (attached) {
                LOGW("Target process lost. Detaching.");
                features.reset(mem, proc.base());
                mem.detach();
                proc.detach();
                attached = false;
                status = "Processo perdido. Aguardando...";
            }
            if (now - lastAttachTry > 1500) {
                lastAttachTry = now;
                ProcessInfo info;
                if (proc.attach(info)) {
                    std::string name(info.name.begin(), info.name.end());
                    LOGI("Process found: " + name + " PID=" + std::to_string(info.pid));
                    if (mem.attach(info.pid)) {
                        attached = true;
                        char buf[256];
                        snprintf(buf, sizeof(buf), "Conectado: %s (PID %u) base 0x%llX",
                            name.c_str(), info.pid, (unsigned long long)info.base);
                        status = buf;
                        LOGI(status);
                    } else {
                        status = "Falha ao abrir processo (rode como Admin).";
                        LOGE(status);
                        proc.detach();
                    }
                } else {
                    status = "Aguardando Free Fire / emulador...";
                }
            }
        }

        WorldContext ctx;
        ctx.screenW = screenW;
        ctx.screenH = screenH;
        ctx.viewMatrix[0] = 1.f; ctx.viewMatrix[5] = 1.f; ctx.viewMatrix[10] = 1.f; ctx.viewMatrix[15] = 1.f;

        int aimTarget = -1;

        if (attached && mem.attached()) {
            uintptr_t base = proc.base();
            // Lê view matrix
            if (offsets::kViewMatrix) {
                bool ok = false;
                auto mat = mem.read<Matrix4x4>(base + offsets::kViewMatrix, &ok);
                if (ok) {
                    static_assert(sizeof(Matrix4x4) == sizeof(float) * 16);
                    memcpy(ctx.viewMatrix, mat.m, sizeof(ctx.viewMatrix));
                }
            }

            // Atualiza entidades
            Vec3 localPos{};
            entities.update(mem, base, localPos);
            const auto& local = entities.local();
            if (local.address) ctx.localPos = local.position;

            // Aimbot
            aimbot.run(ctx, entities.list(), local, cfg.aimbot);
            aimTarget = aimbot.currentTarget();

            // Features periódicas (não precisa a cada frame)
            if (now - lastFeatureTick > 250) {
                features.apply(mem, base, cfg.misc);
                lastFeatureTick = now;
            }

            // Render
            overlay.beginPaintFrame();

            // FOV circle
            if (cfg.aimbot.enabled && cfg.aimbot.showFov) {
                HDC hdc = overlay.hdc();
                HPEN pen = CreatePen(PS_SOLID, 1, RGB(255, 120, 60));
                HGDIOBJ op = SelectObject(hdc, pen);
                HGDIOBJ ob = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));
                int cx = screenW/2, cy = screenH/2, r = (int)cfg.aimbot.fov;
                Ellipse(hdc, cx-r, cy-r, cx+r, cy+r);
                SelectObject(hdc, ob); SelectObject(hdc, op); DeleteObject(pen);
            }

            esp.draw(overlay.hdc(), ctx, entities.list(), local, cfg.esp, aimTarget);
            menu.render(overlay.hdc(), screenW, screenH, cfg, attached, status, fps);
            overlay.endPaintFrame();
        } else {
            // Tela idle (não anexado) - ainda mostra menu/status
            overlay.beginPaintFrame();
            menu.render(overlay.hdc(), screenW, screenH, cfg, attached, status, fps);
            overlay.endPaintFrame();
        }

        // FPS
        frameCount++;
        DWORD now2 = GetTickCount();
        if (now2 - fpsTimer >= 1000) {
            fps = frameCount;
            frameCount = 0;
            fpsTimer = now2;
        }

        // Limita CPU (~120 fps máx no overlay)
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    LOGI("Shutting down...");
    features.reset(mem, proc.base());
    mem.detach();
    proc.detach();
    overlay.destroy();
    Logger::close();
    return 0;
}
