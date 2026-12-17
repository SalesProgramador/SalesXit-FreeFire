#include "game/entity.h"
#include "utils/logger.h"

void EntityManager::update(const Memory& mem, uintptr_t moduleBase, const Vec3& localPos) {
    entities_.clear();
    local_ = {};

    if (!mem.attached() || !moduleBase) return;

    uintptr_t localPtr = mem.read<uintptr_t>(moduleBase + offsets::kLocalPlayer);
    if (localPtr) {
        local_.address = localPtr;
        local_.team = mem.read<int>(localPtr + offsets::kEntTeam);
        local_.health = mem.read<float>(localPtr + offsets::kEntHealth);
        local_.maxHealth = mem.read<float>(localPtr + offsets::kEntMaxHealth);
        local_.position = mem.read<Vec3>(localPtr + offsets::kEntPosition);
        local_.head = mem.read<Vec3>(localPtr + offsets::kEntHeadPos);
        local_.knocked = mem.read<int>(localPtr + offsets::kEntIsKnocked) != 0;
    }

    uintptr_t listPtr = mem.read<uintptr_t>(moduleBase + offsets::kEntityList);
    int count = mem.read<int>(moduleBase + offsets::kEntityCount);
    if (!listPtr || count <= 0 || count > 80) count = 64; // limite seguro

    for (int i = 0; i < count; ++i) {
        uintptr_t entPtr = mem.read<uintptr_t>(listPtr + i * offsets::kEntityStride);
        if (!entPtr || entPtr == local_.address) continue;

        Entity e;
        e.address = entPtr;
        e.health = mem.read<float>(entPtr + offsets::kEntHealth);
        e.maxHealth = mem.read<float>(entPtr + offsets::kEntMaxHealth);
        if (e.maxHealth <= 0.f || e.maxHealth > 500.f) e.maxHealth = 100.f;
        if (e.health <= 0.f || e.health > 500.f) continue;

        e.team = mem.read<int>(entPtr + offsets::kEntTeam);
        e.knocked = mem.read<int>(entPtr + offsets::kEntIsKnocked) != 0;
        e.position = mem.read<Vec3>(entPtr + offsets::kEntPosition);
        e.head = mem.read<Vec3>(entPtr + offsets::kEntHeadPos);
        if (e.head.x == 0.f && e.head.y == 0.f) {
            e.head = e.position;
            e.head.y += 1.6f; // fallback aproximado
        }
        e.name = mem.readString(entPtr + offsets::kEntName, 32);
        if (e.name.empty()) e.name = "Player";

        Vec3 ref = (local_.address ? local_.position : localPos);
        e.distance = ref.distance(e.position);
        entities_.push_back(e);
    }
}
