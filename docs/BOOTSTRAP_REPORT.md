# N64 Semantic Bootstrap — Armorines - Project S.W.A.R.M. (`NARE`)

- **ROM (Read-Only):** `Armorines - Project S.W.A.R.M. (U) [!].z64` (16.0 MiB, `z64 (big-endian)`, `.z64` SHA-1 `d9f55acf77a54eeb7f62577aa5711769ebeadde3`)
- **CIC / Entry:** `CIC-6102 / 7101` | `0x80000400`
- **Source Compiler Fingerprint:** `GCC` (semantic host build uses `clang -std=gnu99`)
- **Code Span:** `~802 KB` `.text` across `2` regions (`3735` `jr $ra`, `2329` non-leaf prologs)
- **Markers:** RNC1(1229), RNC2(11729)

## Semantic-Only Workflow
1. Generate the untouched `N64Recomp` + `RT64` oracle inside `recomp/`.
2. Quarantine `libultra` / RSP microcodes / decompression first in `config/symbol_addrs.txt`.
3. Lift studio C99 into `decomp/src/game/` via `splat64` + `m2c` + Ghidra 12.2 (`MIPS:BE:32:default`).
4. Register lifted functions in `config/overrides.json` and run `python tools/decomp_tools.py bridge`.
5. Run `python tools/decomp_tools.py verify --observer` after each milestone.
