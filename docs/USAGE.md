# Uso

## 1) Compilar

### Visual Studio (recomendado)
```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

O executável sai em `build/bin/Release/SalesXit.exe` (ou similar, conforme gerador).

### MinGW
```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## 2) Configurar
- Copie `config.example.json` para `config.json` ao lado do executável (ou deixe o app criar).
- Ajuste offsets em `src/core/offsets.h` para a versão do seu jogo/emulador e recompile.

## 3) Executar
1. Abra o Free Fire (ou emulador) e entre em uma partida/treino.
2. Execute `SalesXit.exe` **como Administrador**.
3. O overlay deve aparecer no topo da tela e o status mudará para "Conectado...".

## 4) Hotkeys
- **INSERT**: abre/fecha menu
- **END**: encerra com segurança (restaura patches)
- **F5**: salva config
- **RMB (botão direito)**: ativa aimbot (quando `Aim Lock` está OFF)
- **Setas + Enter/Espaço**: navega e ajusta o menu

## 5) Solução de problemas
- **"Aguardando..." infinito**: o processo alvo não foi detectado. Verifique se o emulador está aberto e se o nome do executável está na lista em `src/core/process.cpp`.
- **Conectou mas sem ESP**: offsets de `ViewMatrix`/EntityList incorretos para sua versão.
- **Menu não aparece**: confira se o overlay não está atrás (ele é topmost) e se o jogo está em modo janela/borderless.
- **Sem permissão**: execute como Administrador.

## Segurança / conta
Recursos externos podem ser detectados. Use por sua conta e risco, preferencialmente em ambiente de teste.
