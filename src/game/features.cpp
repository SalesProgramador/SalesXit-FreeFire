#include "game/features.h"

void Features::apply(const Memory& mem, uintptr_t moduleBase, const MiscConfig& cfg) {
    if (!mem.attached() || !moduleBase) return;

    // No recoil: patch simples via flag/valor no endereço configurado.
    // Em muitos setups esse offset aponta para um multiplicador/flag de recoil.
    // Aqui usamos uma escrita defensiva: só escreve se o endereço for legível.
    if (cfg.noRecoil) {
        uintptr_t addr = moduleBase + offsets::kNoRecoilPatch;
        float current = mem.read<float>(addr);
        // Heurística: se parece um valor de recoil válido (0..10), zera.
        if (current >= 0.0f && current <= 10.0f) {
            mem.write<float>(addr, 0.0f);
            recoilPatched_ = true;
        } else {
            // tenta como byte flag
            uint8_t b = mem.read<uint8_t>(addr);
            if (b == 0 || b == 1) { mem.write<uint8_t>(addr, 0); recoilPatched_ = true; }
        }
    } else if (recoilPatched_) {
        // não sabemos o valor original; restaura um padrão seguro (1.0) para float.
        uintptr_t addr = moduleBase + offsets::kNoRecoilPatch;
        float cur = mem.read<float>(addr);
        if (cur == 0.0f) mem.write<float>(addr, 1.0f);
        recoilPatched_ = false;
    }
}

void Features::reset(const Memory& mem, uintptr_t moduleBase) {
    if (!mem.attached() || !moduleBase) return;
    if (recoilPatched_) {
        uintptr_t addr = moduleBase + offsets::kNoRecoilPatch;
        float cur = mem.read<float>(addr);
        if (cur == 0.0f) mem.write<float>(addr, 1.0f);
        recoilPatched_ = false;
    }
}
