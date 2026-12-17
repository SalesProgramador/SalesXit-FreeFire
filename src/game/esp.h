#pragma once
#include "game/entity.h"
#include "utils/config.h"
#include <windows.h>

class Esp {
public:
    void draw(HDC hdc, const WorldContext& ctx, const std::vector<Entity>& entities, const Entity& local, const EspConfig& cfg, int aimTargetIndex);
};
