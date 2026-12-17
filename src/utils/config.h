#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <cstdint>

struct AimbotConfig {
    bool enabled = true;
    bool showFov = true;
    float fov = 120.0f;
    float smooth = 6.0f;
    int bone = 0; // 0=head,1=neck,2=chest
    int key = 0x02; // VK_RBUTTON
    bool teamCheck = true;
    bool knockCheck = true;
    bool aimLock = false;
};

struct EspConfig {
    bool enabled = true;
    bool box = true;
    bool line = true;
    bool name = true;
    bool health = true;
    bool distance = true;
    bool skeleton = false;
    float maxDistance = 250.0f;
};

struct MiscConfig {
    bool noRecoil = false;
    bool crosshair = true;
    bool fps = true;
    bool watermark = true;
    float speed = 1.0f;
};

struct AppConfig {
    AimbotConfig aimbot;
    EspConfig esp;
    MiscConfig misc;
    int menuKey = 0x2D; // VK_INSERT
    std::string processName = "HD-Player.exe";
};

// Serialização JSON bem simples (sem dependências externas)
class Config {
public:
    static bool save(const AppConfig& cfg, const std::string& path);
    static bool load(AppConfig& cfg, const std::string& path);
    static std::string toJson(const AppConfig& cfg);
};
