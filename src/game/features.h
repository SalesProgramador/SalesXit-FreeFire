#pragma once
#include "core/memory.h"
#include "core/offsets.h"
#include "utils/config.h"

class Features {
public:
    void apply(const Memory& mem, uintptr_t moduleBase, const MiscConfig& cfg);
    void reset(const Memory& mem, uintptr_t moduleBase);

private:
    bool recoilPatched_ = false;
};
