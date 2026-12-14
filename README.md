# elpepeetesechetesech
para que gato y el otro que no me acuerdo trabajen

## Qué es esto

Reescritura en Rust de **Eclipse** (cliente para Minecraft Bedrock 1.21.111 en
Android, arm64). El objetivo es terminar con los crashes: que las causas que
vimos en v78 no se puedan escribir y que las que queden no tumben el juego.

Mientras dura la reescritura, la versión que se usa sigue siendo **v78 en C++**, en `legacy/`.

## Dónde está cada cosa

| Ruta | Qué hay |
|---|---|
| `legacy/` | Eclipse v78 (build 71) original, solo como referencia |
| `docs/superpowers/specs/2026-12-13-eclipse-rust-design.md` | **Diseño**: causas de crash, arquitectura, decisiones |
| `docs/superpowers/plans/2026-12-13-eclipse-rust-roadmap.md` | **Hoja de ruta**: las 8 fases y su orden |
| `docs/superpowers/plans/2026-12-13-fase-0-2-cimientos.md` | **Plan detallado** de las fases 0–2, tarea por tarea |
| `docs/porting-status.md` | Estado de cada módulo |
| `docs/testing/device-checklist.md` | Pruebas en el dispositivo |
| `docs/legacy-fixes.md` | Fixes de v78 que el port tiene que incluir |
| `legacy/docs/FIX_CRASH_SHULKER_useItemOn.md` | Cómo se depuró el crash del shulker (minidumps de Breakpad) |

El código Rust (`crates/`, `xtask/`, `offsets/`, `java/`) aparece a medida que se ejecuta el plan de cimientos.

## Requisitos (a partir de la fase 0)

- Rust stable ≥ 1.81 con el target `aarch64-linux-android`
- `cargo install cargo-ndk`
- Android NDK r27 o posterior (`ANDROID_NDK_HOME`)
- Para armar el APK: los mismos de `legacy/tools/build_mc_apk.sh` (apktool, build-tools 35, Java)
