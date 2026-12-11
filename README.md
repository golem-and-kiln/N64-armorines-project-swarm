<div align="center">
  <h1>Armorines - Project S.W.A.R.M. (N64) — Golem Project</h1>
  <p>
    <img src="docs/progress/badge-progress.svg" alt="Progress Status" />
    <img src="docs/progress/badge-named.svg" alt="Named Symbols" />
    <img src="docs/progress/badge-structs.svg" alt="Structs" />
  </p>
  <p>Vibe coded by <a href="https://github.com/sheeshfr"><b>SheeshFr</b></a></p>
</div>

---

**`armorines64-golem`** is the Golem repository for **Armorines - Project S.W.A.R.M.** — Clean-room semantic C99 decompilation, recovered type definitions, symbol maps, hardware docs, and native Windows PC port for **Armorines: Project S.W.A.R.M.** (NTSC-U).

> **Start Here:** New to this codebase? Read the plain-English **[Explorer's Guide (`docs/GUIDE.md`)](docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Current Progress

- **C99 Source Units:** `259` clean files (`102,561` lines, `0` lint findings)
- **Functions & Symbols:** `3,076` semantic C99 functions / `3,322` named symbols
- **Recovered Types:** `2,735` structs / `15,354` named fields / `1,920` named globals

## Subsystem Map (`src/game/`)

| Folder | Files | Purpose |
|---|---:|---|
| [`src/game/actor/`](src/game/actor/) | 26 | Actor allocation, movement weights, hit effects, and entity spawning |
| [`src/game/ai/`](src/game/ai/) | 18 | Enemy/NPC behavior states, pathing, and encounter drops |
| [`src/game/anim/`](src/game/anim/) | 17 | Animation command streams, HUD/text layout tasks, and timing |
| [`src/game/audio/`](src/game/audio/) | 12 | Sound banks, N64 AL/audio DMA channels, voice streams, and music playback |
| [`src/game/boot/`](src/game/boot/) | 12 | Main loop, RDP/RSP/VI DMA setup, display buffers, and scene submission |
| [`src/game/camera/`](src/game/camera/) | 10 | Camera projection, target tracking, and viewport math |
| [`src/game/core/`](src/game/core/) | 20 | Core engine tasks, draw slots, overlays, and mesh submission |
| [`src/game/math/`](src/game/math/) | 6 | Vector, matrix, interpolation, and N64 matrix/vector math helpers |
| [`src/game/menu/`](src/game/menu/) | 17 | Pause menus, inventory UI, status screens, and dialog panels |
| [`src/game/mission/`](src/game/mission/) | 38 | Mission subsystem routines and state |
| [`src/game/player/`](src/game/player/) | 27 | Player state machine, actions, and movement physics |
| [`src/game/render/`](src/game/render/) | 34 | Scene rendering, particle emitters, lighting, and draw queues |
| [`src/game/world/`](src/game/world/) | 22 | World state, sound bank/save tasks, pad polling, and channel management |

## Repository Structure

- `src/game/` — Clean-room semantic C99 source units organized by subsystem
- `include/` — Game, engine, and subsystem header files
- `config/` — Symbol tables (`symbol_addrs.txt`), function catalogs, and override manifests
- `docs/` — Explorer's Guide (`GUIDE.md`), architecture notes, hardware atlases, and progress badges
- `bridge/` — Auto-generated ABI glue connecting C99 units to a local recompiler (no manual editing needed)
- `pc-port/` — Native Windows C/C++ PC port source (`N64Recomp` + `RT64` + `SDL2` + `Golem Overlay`)

## PC Port & Golem Play

Native Windows x64 PC port in [`pc-port/`](pc-port/) built on `N64Recomp` + `RSPRecomp` + `N64ModernRuntime` + `RT64` + `SDL2` + Golem Overlay (`F1` settings, quicksave/load, twin-stick/KB+M/classic bindings, menu mouse UX). Compiled builds and mods for **Golem Play** will be published via this repository's GitHub Releases (paired with your own legally dumped NTSC-U `.z64` ROM).

## Legal & Clean-Room Notice

This is an unofficial clean-room project and is not affiliated with or endorsed by the original publisher or rights holders.

This repository contains **no copyrighted game assets, retail binaries, raw disassembly, static recompilation output, or console SDK files**.

To verify or build locally, supply your own legally dumped copy of **Armorines - Project S.W.A.R.M. (U) [!]** (`armorines_project_swarm.z64`):

- **Size:** `16,777,216` bytes
- **SHA-1:** `d9f55acf77a54eeb7f62577aa5711769ebeadde3`
- **SHA-256:** `6c999d00089e384a1d85bec52c3474d789f905a49726fc1d901cdc367ebf7524`
