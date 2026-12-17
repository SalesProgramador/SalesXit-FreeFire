#pragma once
#include <cstdint>

// -----------------------------------------------------------------------------
// Offsets / signatures
// -----------------------------------------------------------------------------
// Free Fire (emulador) atualiza offsets com frequência. Centralize tudo aqui.
// Valores abaixo são um PROFILE DE EXEMPLO para emulador (LDPlayer/BlueStacks).
// Ajuste para a versão do jogo que você está usando.
// Dica: use AOB scan (pattern) para resilência entre updates.
// -----------------------------------------------------------------------------

namespace offsets {
    // Processo / módulo
    constexpr const char* kProcessName = "HD-Player.exe";     // LDPlayer (padrão). Alternativas: Bluestacks.exe, MSIAppPlayer.exe
    constexpr const char* kModuleName  = "HD-Player.exe";     // módulo base (ajuste se o jogo rodar em lib nativa)

    // Base do jogo (exemplo). Em muitos setups o jogo roda dentro do emulador;
    // se você mapear a lib nativa (libil2cpp.so / libunity.so) no guest, aponte aqui.
    constexpr uintptr_t kGameBase = 0x0; // 0 = resolver dinamicamente

    // View / camera
    constexpr uintptr_t kViewMatrix       = 0x1A2B3C0; // matrix 4x4 (float[16])
    constexpr uintptr_t kViewAngles       = 0x1A2B4D0; // vec2 pitch/yaw
    constexpr uintptr_t kLocalPlayer      = 0x1A30F10; // ptr

    // Entity list
    constexpr uintptr_t kEntityList       = 0x1A40A20; // ptr para lista
    constexpr uintptr_t kEntityCount      = 0x1A40A28; // int
    constexpr uintptr_t kEntityStride     = 0x8;       // distância entre entradas

    // Entity offsets
    constexpr uintptr_t kEntIsValid       = 0x8;
    constexpr uintptr_t kEntTeam          = 0x3C;
    constexpr uintptr_t kEntHealth        = 0xA8;
    constexpr uintptr_t kEntMaxHealth     = 0xAC;
    constexpr uintptr_t kEntIsKnocked     = 0x1C4;
    constexpr uintptr_t kEntName          = 0x1F0;     // char[32] / ptr
    constexpr uintptr_t kEntPosition      = 0x120;     // vec3
    constexpr uintptr_t kEntHeadPos       = 0x160;     // vec3
    constexpr uintptr_t kEntBoneBase      = 0x2A0;     // ptr bones
    constexpr uintptr_t kEntVelocity      = 0x14C;     // vec3

    // Weapon / recoil
    constexpr uintptr_t kWeaponManager    = 0x1A55B00;
    constexpr uintptr_t kCurrentWeapon    = 0x48;
    constexpr uintptr_t kWeaponRecoil     = 0x2F8;     // float
    constexpr uintptr_t kWeaponSpread     = 0x2FC;     // float

    // Bones (índices típicos; ajuste conforme o rig do personagem)
    namespace bone {
        constexpr int Head      = 8;
        constexpr int Neck      = 7;
        constexpr int Chest     = 6;
        constexpr int Pelvis    = 0;
        constexpr int LeftHand  = 11;
        constexpr int RightHand = 14;
        constexpr int LeftFoot  = 3;
        constexpr int RightFoot = 6;
    }

    // Assinaturas (AOB) para resolução dinâmica (exemplos/placeholders seguros)
    // Formato: "??" = wildcard
    constexpr const char* kSigViewMatrix  = "48 8D 0D ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 85 C0";
    constexpr const char* kSigLocalPlayer = "48 8B 1D ?? ?? ?? ?? 48 85 DB 74 ?? 48 8B CB";
    constexpr const char* kSigEntityList  = "48 8B 0D ?? ?? ?? ?? 48 8B 5C 24 ?? 48 83 C4 28";
}
