#pragma once
#include "utils/math.h"
#include "core/memory.h"
#include "core/offsets.h"
#include <string>
#include <vector>

struct Entity {
    uintptr_t address = 0;
    int team = 0;
    float health = 0.f;
    float maxHealth = 100.f;
    bool knocked = false;
    Vec3 position{};
    Vec3 head{};
    std::string name;
    float distance = 0.f;

    bool isValid() const {
        return address != 0 && health > 0.f && health <= 300.f;
    }
};

class EntityManager {
public:
    void update(const Memory& mem, uintptr_t moduleBase, const Vec3& localPos);
    const std::vector<Entity>& list() const { return entities_; }
    const Entity& local() const { return local_; }
    bool hasLocal() const { return local_.address != 0; }

private:
    std::vector<Entity> entities_;
    Entity local_;
};

struct WorldContext {
    float viewMatrix[16] = {};
    int screenW = 1920;
    int screenH = 1080;
    Vec3 localPos{};
    int localTeam = 0;
};
