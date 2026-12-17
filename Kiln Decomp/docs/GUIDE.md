# Armorines - Project S.W.A.R.M. (U) [!] â€” Explorer's Guide

A plain-English map of the **Armorines - Project S.W.A.R.M. (U) [!]** semantic C99 codebase for researchers, modders, and contributors.

## Quick Stats

- **Source Units:** `259` C99 files (`102,561` lines, `0` readability lint findings)
- **Functions & Symbols:** `3,076` lifted functions / `3,322` named symbols
- **Recovered Types:** `2,735` structs, `15,354` named fields, `1,920` named globals

## Where to Find Things (`src/game/`)

| Subsystem | Files | What It Controls | Example Entry Points |
|---|---:|---|---|
| [`actor/`](../src/game/actor/) | 26 | Actor allocation, movement weights, hit effects, and entity spawning | `ActorFx_Update_0001`, `ActorFx_Update_0002`, `ActorFx_Update_0003` |
| [`ai/`](../src/game/ai/) | 18 | Enemy/NPC behavior states, pathing, and encounter drops | `Ai_Update_0001`, `Ai_Calc_0002`, `Ai_Dispatch_0003` |
| [`anim/`](../src/game/anim/) | 17 | Animation command streams, HUD/text layout tasks, and timing | `AnimPose_Update_0001`, `AnimPose_Update_0002`, `AnimPose_Get_0003` |
| [`audio/`](../src/game/audio/) | 12 | Sound banks, SPU2 channels, voice streams, and music playback | `AudioMix_Update_0001`, `SwarmAudio_GetStateBuffer`, `AudioMix_Stub_0002` |
| [`boot/`](../src/game/boot/) | 12 | Main loop, GS/VIF1 DMA setup, display buffers, and scene submission | `Boot_Update_0001`, `Boot_Update_0002`, `Boot_Update_0003` |
| [`camera/`](../src/game/camera/) | 10 | Camera projection, target tracking, and viewport math | `Camera_Update_0001`, `Camera_Update_0002`, `Camera_Update_0003` |
| [`core/`](../src/game/core/) | 20 | Core engine tasks, draw slots, overlays, and mesh submission | `CoreCmd_Update_0001`, `CoreCmd_Update_0002`, `CoreCmd_Update_0003` |
| [`math/`](../src/game/math/) | 6 | Vector, matrix, interpolation, and VU0 math helpers | `Math_Update_0001`, `Math_Update_0002`, `Math_Update_0003` |
| [`menu/`](../src/game/menu/) | 17 | Pause menus, inventory UI, status screens, and dialog panels | `Menu_Update_0001`, `Menu_Get_0002`, `Menu_Update_0003` |
| [`mission/`](../src/game/mission/) | 38 | Mission subsystem routines and state | `MissionCore_Update_0001`, `MissionCore_Update_0002`, `MissionCore_Update_0003` |
| [`player/`](../src/game/player/) | 27 | Player state machine, actions, and movement physics | `PlayerMove_Calc_0001`, `PlayerMove_Update_0002`, `PlayerMove_Stub_0003` |
| [`render/`](../src/game/render/) | 34 | Scene rendering, particle emitters, lighting, and draw queues | `RenderDl_Update_0001`, `RenderDl_Update_0002`, `RenderDl_Update_0003` |
| [`world/`](../src/game/world/) | 22 | World state, sound bank/save tasks, pad polling, and channel management | `WorldGrid_Stub_0001`, `WorldGrid_Update_0002`, `WorldGrid_Update_0003` |

## Repository Layout Explained

- **`src/game/`** â€” The readable C99 game code, organized by subsystem folder. Every file is standard C99 with named functions, structs, and fields.
- **`include/`** â€” Header files (`*.h`) defining recovered game structs, constants, and function prototypes, mirroring `src/game/`.
- **`config/symbol_addrs.txt`** â€” Master address-to-name map (`Symbol = 0xADDR;`) for every function and global variable. Ideal for importing into Ghidra or Binary Ninja.
- **`bridge/`** â€” Auto-generated ABI glue (`semantic_bridge.c` / `.h`) that connects these C99 functions to a local static recompiler. You do **not** need to read or edit these files to understand the game.
- **`docs/`** â€” Progress telemetry (`progress/`), hardware/memory documentation, and this guide.

## Browsing & Local Syntax Check

- **Search a function or global address:** look up any name in `config/symbol_addrs.txt` (or `config/functions_catalog.json`).
- **Compile-check any C file locally** (requires Clang):

```sh
clang -std=gnu99 -fsyntax-only -Wall -Wextra -Werror -Iinclude -Isrc/game src/game/<subsystem>/<file>.c
```

