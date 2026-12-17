# Offsets (Guia)

Os offsets ficam em `src/core/offsets.h`. Eles **mudam a cada atualização** do jogo/emulador, então você precisa atualizar para a sua versão.

## Onde ajustar

- `kLocalPlayer` - ponteiro do player local
- `kEntityList` / `kEntityCount` / `kEntityStride` - lista de entidades
- `kViewMatrix` - matriz de visão (world-to-screen)
- `kEntHealth`, `kEntTeam`, `kEntPosition`, `kEntHeadPos` etc. - campos da entidade
- `kNoRecoilPatch` - endereço/flag usado pelo recurso de no-recoil

## Como obter offsets

1. Use uma ferramenta de análise de memória (Cheat Engine, ReClass, IDA/Ghidra no binário) **na sua própria cópia** para localizar estruturas.
2. Confirme a `view matrix` encontrando uma matriz 4x4 que projeta corretamente as posições do mundo para a tela.
3. Confirme entidades comparando contagem/health/posição com o estado real da partida.
4. Atualize os valores em `offsets.h` e recompile.

## Dicas

- Se o ESP não aparece, o primeiro suspeito é `kViewMatrix` (ou a ordem da matriz).
- Se conecta mas não lista players, revise `kEntityList/kEntityCount/kEntityStride`.
- Se o aimbot move a mira errado, revise `kEntHeadPos` e a resolução/tela.
- Mantenha `teamCheck` ligado para evitar mirar em aliados.

> Este projeto não distribui offsets proprietários de versões específicas. Você é responsável por manter seus próprios offsets atualizados.
