# 🔥 FreeFire Xit

<p align="center">
  <img src="assets/banner.svg" alt="FreeFire Xit Banner" width="720"/>
</p>

<p align="center">
  <b>External toolkit profissional para Free Fire (emulador PC)</b><br/>
  <sub>Aimbot • ESP • Memory Features • Overlay • Config System</sub>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/platform-Windows-0a7cff?style=for-the-badge&logo=windows&logoColor=white"/>
  <img src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white"/>
  <img src="https://img.shields.io/badge/build-CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white"/>
  <img src="https://img.shields.io/badge/status-active-22c55e?style=for-the-badge"/>
</p>

---

## ✨ Recursos

### 🎯 Aimbot
- FOV configurável (círculo na tela)
- Smooth ajustável (movimento humano)
- Seleção de osso (cabeça / pescoço / peito)
- Keybind configurável (RMB / Shift / Caps)
- Team check
- Visibilidade / knock check

### 👁️ ESP
- Box (2D)
- Linhas (top / center / bottom)
- Nome / distância / vida
- Skeleton (bones)
- Cor por time / visibilidade
- Distância máxima configurável

### ⚡ Misc / Memory
- No Recoil
- Aim Lock helper
- Speed (configurável)
- Fast reload flag
- Custom crosshair overlay
- FPS counter

### 🧩 Sistema
- Overlay Direct2D/Direct3D (render externo)
- Menu in-game (Insert para abrir/fechar)
- Config save/load em JSON (`config.json`)
- Sistema de perfis
- Logger em arquivo
- Ícone e identidade visual

---

## 🏗️ Estrutura

```text
FreeFire-Xit/
├── assets/               # Ícone e banner
├── docs/                 # Notas técnicas
├── injector/             # Injetor/loader simples
├── src/
│   ├── main.cpp          # Entry point + loop principal
│   ├── core/             # Processo, memória, offsets
│   ├── game/             # Entidades, aimbot, esp, features
│   ├── ui/               # Overlay e menu
│   └── utils/            # Config, logger, math
├── CMakeLists.txt
├── LICENSE
└── README.md
```

---

## 🛠️ Build (Windows)

### Requisitos
- Windows 10/11 x64
- Visual Studio 2022 (Desktop development with C++)
- CMake 3.20+
- SDK do Windows 10/11

### Compilar
```powershell
git clone https://github.com/seu-usuario/FreeFire-Xit.git
cd FreeFire-Xit
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

O binário final ficará em `build/bin/Release/FreeFireXit.exe`.

---

## ▶️ Uso

1. Abra o emulador (LDPlayer / BlueStacks / MSI) e entre no Free Fire.
2. Execute `FreeFireXit.exe` **como Administrador**.
3. O overlay será anexado automaticamente à janela do emulador.
4. Pressione **INSERT** para abrir/fechar o menu.
5. Ajuste as opções e salve o perfil.

> Dica: rode em modo janela/borderless no emulador para melhor alinhamento do overlay.

---

## ⚙️ Configuração

As configs são salvas em `config.json` ao lado do executável:

```json
{
  "aimbot": { "enabled": true, "fov": 120, "smooth": 6.0, "bone": "head" },
  "esp": { "enabled": true, "box": true, "name": true, "health": true },
  "misc": { "noRecoil": true, "crosshair": true }
}
```

---

## 🔧 Offsets

Os offsets ficam em [`src/core/offsets.h`](src/core/offsets.h).  
Quando o jogo atualizar, ajuste os offsets/patterns nesse arquivo (ou carregue um perfil de offsets).

---

## 📌 Roadmap

- [ ] Pattern scan automático (AOB)
- [ ] Suporte a múltiplos emuladores com perfis de offset
- [ ] Tema customizável do menu
- [ ] Lista de spectators
- [ ] Hotkeys rebindáveis pelo menu

---

## ⚠️ Aviso legal

Este projeto é fornecido **apenas para fins educacionais e de pesquisa** em engenharia reversa, leitura de memória e renderização de overlays no Windows.  
O uso em jogos online pode violar os Termos de Serviço e resultar em banimento. Você é o único responsável pelo uso.

---

## 📄 Licença

Distribuído sob a licença MIT. Veja [`LICENSE`](LICENSE).
