# Estado del port a Rust

Estados: **pendiente** · **portado** (compila, tests en verde) · **verificado** (pasa su fila de `testing/device-checklist.md`).
Fase según `superpowers/plans/2026-12-13-eclipse-rust-roadmap.md`.

## Cimientos (fases 0–2)

| Pieza | Origen en v78 | Fase | Estado |
|---|---|---|---|
| Workspace + `xtask build` | `tools/build_native.sh` | 0 | pendiente |
| Arranque / JNI_OnLoad | `main.cpp` (`JNI_OnLoad`, `hack_thread`) | 1 | pendiente |
| Exports JNI de `Platform2` | `main.cpp`, `eclipse_ui.h`, `screenbuttons_eclipse.h` | 1 | pendiente |
| Guardia de versión | — (nuevo) | 1 | pendiente |
| Exportador de crashdumps | `crashdump_eclipse.h` | 1 | pendiente |
| Lectura segura de memoria | `KittyMemory` | 2 | pendiente |
| Hooks tipados + `catch_unwind` | `A64HookFunction`/`DobbyHook` en `main.cpp` | 2 | pendiente |
| Parches de bytes | `KittyMemory/MemoryPatch` | 2 | pendiente |

## Módulos y UI

| Archivo v78 | Líneas | Fase | Estado |
|---|---|---|---|
| `anchoraura3_eclipse.h` | 419 | 6 | pendiente |
| `anchorhelper_eclipse.h` | 65 | 6 | pendiente |
| `anticrystal_eclipse.h` | 69 | 6 | pendiente |
| `autoanchor_eclipse.h` | 417 | 6 | pendiente |
| `autobed_eclipse.h` | 406 | 6 | pendiente |
| `autocity_eclipse.h` | 519 | 6 | pendiente |
| `autocrystal_eclipse.h` | 374 | 6 | pendiente |
| `autocrystalx_eclipse.h` | 769 | 6 | pendiente |
| `autohotbar_eclipse.h` | 178 | 6 | pendiente |
| `autotrap_eclipse.h` | 235 | 6 | pendiente |
| `backgrounds_eclipse.h` | 275 | 3 | pendiente |
| `bgfilter_eclipse.h` | 159 | 3 | pendiente |
| `Chams.h` | 221 | 5 | pendiente |
| `charms_eclipse.h` | 723 | 5 | pendiente |
| `chat_eclipse.h` | 216 | 6 | pendiente |
| `clickgui_eclipse.h` | 1162 | 3 | pendiente |
| `commands_eclipse.h` | 186 | 6 | pendiente |
| `crashdump_eclipse.h` | 105 | 1 | pendiente |
| `crystalaura_eclipse.h` | 237 | 6 | pendiente |
| `crystalchams_eclipse.h` | 116 | 5 | pendiente |
| `crystal_common_eclipse.h` | 837 | 6 | pendiente |
| `crystalhelper_eclipse.h` | 61 | 6 | pendiente |
| `crystalplacer_eclipse.h` | 114 | 6 | pendiente |
| `draw3d_eclipse.h` | 197 | 5 | pendiente |
| `eclipse_client.h` | 31 | 6 | pendiente |
| `eclipse_ui.h` | 2369 | 3 | pendiente |
| `explosives_eclipse.h` | 962 | 6 | pendiente |
| `fakeplayer_eclipse.h` | 956 | 6 | pendiente |
| `fly2_eclipse.h` | 86 | 4 | pendiente |
| `fly_eclipse.h` | 483 | 4 | pendiente |
| `hook_classes.h` | 521 | 3 | pendiente |
| `hook_utils.h` | 304 | 3 | pendiente |
| `hotkeys.h` | 355 | 3 | pendiente |
| `killaurar_eclipse.h` | 1621 | 6 | pendiente |
| `lang_eclipse.h` | 1236 | 3 | pendiente |
| `menu.h` | 989 | 3 | pendiente |
| `menu_utils.h` | 833 | 3 | pendiente |
| `nametags_eclipse.h` | 305 | 5 | pendiente |
| `netinject_eclipse.h` | 229 | 6 | pendiente |
| `norender_eclipse.h` | 107 | 4 | pendiente |
| `offhand_eclipse.h` | 230 | 6 | pendiente |
| `offsets.h` | 319 | 3 | pendiente |
| `packetmine_eclipse.h` | 494 | 6 | pendiente |
| `pillar_eclipse.h` | 113 | 6 | pendiente |
| `pistoncrystal_eclipse.h` | 506 | 6 | pendiente |
| `platform_eclipse.h` | 153 | 6 | pendiente |
| `plus999aura_eclipse.h` | 1532 | 6 | pendiente |
| `popcounter_eclipse.h` | 269 | 6 | pendiente |
| `render_extras.h` | 523 | 5 | pendiente |
| `RGB.h` | 32 | 3 | pendiente |
| `safeguard_eclipse.h` | 20 | 4 | pendiente |
| `screenbuttons_eclipse.h` | 271 | 3 | pendiente |
| `selftrap_eclipse.h` | 204 | 6 | pendiente |
| `surround_eclipse.h` | 375 | 6 | pendiente |
| `theme_eclipse.h` | 336 | 3 | pendiente |
| `variables.h` | 2866 | 3 | pendiente |
| `Vector.h` | 306 | 3 | pendiente |
| `viewmodel_eclipse.h` | 111 | 4 | pendiente |
| `visuals_eclipse.h` | 1098 | 5 | pendiente |
| `worldesp_eclipse.h` | 737 | 5 | pendiente |
| `worldrender_eclipse.h` | 941 | 5 | pendiente |
| `main.cpp` (hooks y parches de movimiento/cámara/mundo) | 1920 | 4 | pendiente |

Datos que no se portan como código: `stb_image.h` (→ crate `image`), `ProductSansRegular.h` y `fondo_default.h` e `Images/*.h` (→ archivos en `assets/`), `build_info.h` (→ lo genera `xtask`).
