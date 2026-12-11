# Armorines: Project S.W.A.R.M. (U) [!] — Native Windows PC Port

Native Windows x64 static recompilation port of **Armorines: Project S.W.A.R.M. (U) [!]** (`NARE`), built on `N64Recomp` + `RSPRecomp` (`aspMain`) + prebuilt `N64ModernRuntime` (`librecomp` / `ultramodern`) + `RT64` (Vulkan / Direct3D 12) + `SDL2` + Dear ImGui.

## Requirements

- Retail US ROM `Armorines - Project S.W.A.R.M. (U) [!].z64` (not bundled). Place it next to `ArmorinesPort.exe`, configure it via **Settings (F1)**, or pass `--rom "<path>"`.
- Vulkan 1.2+ or Direct3D 12 GPU driver on Windows 10/11 (x64).

## Building

```powershell
cmake --preset windows-clang-release
cmake --build build
```

Outputs are staged into `out/ArmorinesPort.exe` and `out/SDL2.dll`, with unit test `build/test_controls.exe`.

## Controls & Hotkeys

| Hotkey | Action |
|---|---|
| `F1` | Open / close PC Port Settings overlay |
| `F5` | Quicksave (`userdata/savestates/slot_0.armss`) |
| `F9` | Quickload (`userdata/savestates/slot_0.armss`) |
| `F11` / `Alt+Enter` | Toggle borderless fullscreen |
| `F12` | Open Bug Report modal (saves bundle under `userdata/reports/`) |
| `P` | Toggle audio mute |
| `Ctrl+Q` | Exit |

Four input profiles are included (`Retro N64`, `Modern Twin Stick`, `Mouse & Keyboard`, and `Custom` rebinding), plus menu mouse navigation in frontend/pause menus.

## License

GNU General Public License v3.0 — see [LICENSE](LICENSE).
