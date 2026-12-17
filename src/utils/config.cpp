#include "utils/config.h"
#include <cstdio>

static std::string b2s(bool v) { return v ? "true" : "false"; }

static bool parseBool(const std::string& s, size_t pos, bool def) {
    auto t = s.find("true", pos);
    auto f = s.find("false", pos);
    if (t != std::string::npos && (f == std::string::npos || t < f)) {
        // garante que pertence à mesma chave (heurística simples)
        if (t - pos < 40) return true;
    }
    if (f != std::string::npos && (t == std::string::npos || f < t)) {
        if (f - pos < 40) return false;
    }
    return def;
}

static float parseFloat(const std::string& s, const std::string& key, float def) {
    auto p = s.find("\"" + key + "\"");
    if (p == std::string::npos) return def;
    p = s.find(':', p);
    if (p == std::string::npos) return def;
    try { return std::stof(s.substr(p + 1)); } catch (...) { return def; }
}

static int parseInt(const std::string& s, const std::string& key, int def) {
    auto p = s.find("\"" + key + "\"");
    if (p == std::string::npos) return def;
    p = s.find(':', p);
    if (p == std::string::npos) return def;
    try { return std::stoi(s.substr(p + 1)); } catch (...) { return def; }
}

static std::string parseString(const std::string& s, const std::string& key, const std::string& def) {
    auto p = s.find("\"" + key + "\"");
    if (p == std::string::npos) return def;
    p = s.find('"', s.find(':', p) + 1);
    if (p == std::string::npos) return def;
    auto e = s.find('"', p + 1);
    if (e == std::string::npos) return def;
    return s.substr(p + 1, e - p - 1);
}

static bool parseBoolKey(const std::string& s, const std::string& key, bool def) {
    auto p = s.find("\"" + key + "\"");
    if (p == std::string::npos) return def;
    return parseBool(s, p, def);
}

std::string Config::toJson(const AppConfig& c) {
    std::ostringstream o;
    o << "{\n";
    o << "  \"processName\": \"" << c.processName << "\",\n";
    o << "  \"menuKey\": " << c.menuKey << ",\n";
    o << "  \"aimbot\": {\n";
    o << "    \"enabled\": " << b2s(c.aimbot.enabled) << ",\n";
    o << "    \"showFov\": " << b2s(c.aimbot.showFov) << ",\n";
    o << "    \"fov\": " << c.aimbot.fov << ",\n";
    o << "    \"smooth\": " << c.aimbot.smooth << ",\n";
    o << "    \"bone\": " << c.aimbot.bone << ",\n";
    o << "    \"key\": " << c.aimbot.key << ",\n";
    o << "    \"teamCheck\": " << b2s(c.aimbot.teamCheck) << ",\n";
    o << "    \"knockCheck\": " << b2s(c.aimbot.knockCheck) << ",\n";
    o << "    \"aimLock\": " << b2s(c.aimbot.aimLock) << "\n";
    o << "  },\n";
    o << "  \"esp\": {\n";
    o << "    \"enabled\": " << b2s(c.esp.enabled) << ",\n";
    o << "    \"box\": " << b2s(c.esp.box) << ",\n";
    o << "    \"line\": " << b2s(c.esp.line) << ",\n";
    o << "    \"name\": " << b2s(c.esp.name) << ",\n";
    o << "    \"health\": " << b2s(c.esp.health) << ",\n";
    o << "    \"distance\": " << b2s(c.esp.distance) << ",\n";
    o << "    \"skeleton\": " << b2s(c.esp.skeleton) << ",\n";
    o << "    \"maxDistance\": " << c.esp.maxDistance << "\n";
    o << "  },\n";
    o << "  \"misc\": {\n";
    o << "    \"noRecoil\": " << b2s(c.misc.noRecoil) << ",\n";
    o << "    \"crosshair\": " << b2s(c.misc.crosshair) << ",\n";
    o << "    \"fps\": " << b2s(c.misc.fps) << ",\n";
    o << "    \"watermark\": " << b2s(c.misc.watermark) << ",\n";
    o << "    \"speed\": " << c.misc.speed << "\n";
    o << "  }\n";
    o << "}\n";
    return o.str();
}

bool Config::save(const AppConfig& cfg, const std::string& path) {
    std::ofstream f(path, std::ios::out | std::ios::trunc);
    if (!f.is_open()) return false;
    f << toJson(cfg);
    return true;
}

bool Config::load(AppConfig& cfg, const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) return false;
    std::stringstream ss; ss << f.rdbuf();
    std::string s = ss.str();
    cfg.processName = parseString(s, "processName", cfg.processName);
    cfg.menuKey = parseInt(s, "menuKey", cfg.menuKey);

    cfg.aimbot.enabled = parseBoolKey(s, "enabled", cfg.aimbot.enabled); // first enabled = aimbot (order in file)
    // parse by section more accurately:
    auto a = s.find("\"aimbot\"");
    auto e = s.find("\"esp\"");
    auto m = s.find("\"misc\"");
    if (a != std::string::npos) {
        std::string sec = s.substr(a, (e == std::string::npos ? s.size() : e) - a);
        cfg.aimbot.enabled = parseBoolKey(sec, "enabled", cfg.aimbot.enabled);
        cfg.aimbot.showFov = parseBoolKey(sec, "showFov", cfg.aimbot.showFov);
        cfg.aimbot.fov = parseFloat(sec, "fov", cfg.aimbot.fov);
        cfg.aimbot.smooth = parseFloat(sec, "smooth", cfg.aimbot.smooth);
        cfg.aimbot.bone = parseInt(sec, "bone", cfg.aimbot.bone);
        cfg.aimbot.key = parseInt(sec, "key", cfg.aimbot.key);
        cfg.aimbot.teamCheck = parseBoolKey(sec, "teamCheck", cfg.aimbot.teamCheck);
        cfg.aimbot.knockCheck = parseBoolKey(sec, "knockCheck", cfg.aimbot.knockCheck);
        cfg.aimbot.aimLock = parseBoolKey(sec, "aimLock", cfg.aimbot.aimLock);
    }
    if (e != std::string::npos) {
        std::string sec = s.substr(e, (m == std::string::npos ? s.size() : m) - e);
        cfg.esp.enabled = parseBoolKey(sec, "enabled", cfg.esp.enabled);
        cfg.esp.box = parseBoolKey(sec, "box", cfg.esp.box);
        cfg.esp.line = parseBoolKey(sec, "line", cfg.esp.line);
        cfg.esp.name = parseBoolKey(sec, "name", cfg.esp.name);
        cfg.esp.health = parseBoolKey(sec, "health", cfg.esp.health);
        cfg.esp.distance = parseBoolKey(sec, "distance", cfg.esp.distance);
        cfg.esp.skeleton = parseBoolKey(sec, "skeleton", cfg.esp.skeleton);
        cfg.esp.maxDistance = parseFloat(sec, "maxDistance", cfg.esp.maxDistance);
    }
    if (m != std::string::npos) {
        std::string sec = s.substr(m);
        cfg.misc.noRecoil = parseBoolKey(sec, "noRecoil", cfg.misc.noRecoil);
        cfg.misc.crosshair = parseBoolKey(sec, "crosshair", cfg.misc.crosshair);
        cfg.misc.fps = parseBoolKey(sec, "fps", cfg.misc.fps);
        cfg.misc.watermark = parseBoolKey(sec, "watermark", cfg.misc.watermark);
        cfg.misc.speed = parseFloat(sec, "speed", cfg.misc.speed);
    }
    return true;
}
