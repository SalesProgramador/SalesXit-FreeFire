#pragma once
#include "game/entity.h"
#include "utils/config.h"

class Aimbot {
public:
    void run(const WorldContext& ctx, const std::vector<Entity>& entities, const Entity& local, const AimbotConfig& cfg);
    int currentTarget() const { return targetIndex_; }

private:
    int targetIndex_ = -1;
};
