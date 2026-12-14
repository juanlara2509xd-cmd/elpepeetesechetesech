# Eclipse en Rust — Hoja de ruta (plan maestro)

> **Para agentes:** este documento NO se ejecuta directamente. Ordena los planes
> detallados de cada fase. Cada fase se ejecuta desde su propio plan en
> `docs/superpowers/plans/`, con superpowers:subagent-driven-development o
> superpowers:executing-plans.

**Spec:** `docs/superpowers/specs/2026-12-13-eclipse-rust-design.md`

## Por qué hay varios planes

El diseño cubre subsistemas independientes (cimientos, UI, visuales, combate,
herramientas). Las firmas exactas que necesitan las fases 3–6 dependen de lo que
salga de las fases 1–2 (cómo queda `GameCx`, qué campos tiene `WorldSnapshot`,
qué funciones del juego se verificaron en el dispositivo). Escribir hoy el
detalle de la fase 6 sería inventar interfaces. Por eso:

- **Fases 0–2: plan detallado listo** → `2026-12-13-fase-0-2-cimientos.md`.
- **Fases 3–8:** al empezar cada una se escribe su plan detallado con
  superpowers:writing-plans, partiendo de este documento, del spec y del código
  real que ya exista. Cada plan nuevo se enlaza en la tabla de abajo.

## Reglas que valen para todas las fases

1. Ningún crate de módulos ni de UI usa `unsafe` (`#![forbid(unsafe_code)]`).
   Lo que haga falta del juego entra por `eclipse-sdk`, con firma en `offsets/*.toml`.
2. Solo el hilo del juego toca memoria del juego (spec §6.4).
3. Todo export JNI y todo hook pasa por `eclipse_hook::guarded` (spec §6.2).
4. Un módulo se marca "portado" en `docs/porting-status.md` cuando compila con
   tests; "verificado" cuando pasa su fila de `docs/testing/device-checklist.md`.
5. Si se arregla un crash en `legacy/` durante la reescritura, se anota en
   `docs/legacy-fixes.md` y la fase que porte ese módulo lo incluye.
6. Se compara contra el código de `legacy/` en cada port: misma matemática,
   mismas constantes, mismos valores por defecto de la config.

## Fases

| Fase | Plan | Entrega | Criterio de salida |
|---|---|---|---|
| 0–2 Cimientos | [`2026-12-13-fase-0-2-cimientos.md`](2026-12-13-fase-0-2-cimientos.md) | Workspace, `xtask build`, `eclipse-mem`, `eclipse-offsets`, `eclipse-sdk` (guardia de versión), `eclipse-hook` (Dobby + `guarded`), `eclipse-android` (JNI, crashdump, arranque) | En el dispositivo: el juego arranca con el `.so` Rust, detecta 1.21.111, engancha `LocalPlayer::normalTick`, y con la feature `chaos` sobrevive a pánicos repetidos |
| 3 Núcleo + UI | *(por escribir)* | `eclipse-core` (Module, Registry, Settings, Config compatible, WorldSnapshot, canal de comandos, i18n, keybinds, tecla de pánico), `eclipse-ui` (dear-imgui-rs + renderer GLES3 en `glow`, menú, ClickGUI, temas, fondos, filtros de fondo, botones en pantalla, notificaciones, página Diagnóstico) | El menú se ve como v78; una config real de v78 carga y se vuelve a guardar sin perder claves |
| 4 Movimiento y parches | *(por escribir)* | Speed, Jump, Gravity, Water/Lava, NoClip, NoSlowDown, FullBright, FOV, NoHurtCam, cámaras, FastDrop, BlockReach, FastBridge, Fly, Fly2, ViewModel, SwingSpeed, NoRender, SafeGuard | Paridad en dispositivo |
| 5 Render y visuales | *(por escribir)* | `eclipse-render` (proyección, draw3d, render en el mundo con `glDrawElementsInstanced`/`eglSwapBuffers`), ESP, HoleESP/AllESP, Nametags, TargetHUD, ItemCounter, PearlTracker, LogSpot, Waypoints, Chams, CrystalChams, Charms | Paridad en dispositivo; el overlay no lee punteros del juego |
| 6 Combate y PvP | *(por escribir)* | `eclipse-math` (rotaciones de KillauraR/+999Aura, daño de explosiones, objetivos), KillauraR, +999Aura, suite de cristales, explosivos, Surround/SelfTrap/AutoTrap/Platform/Pillar, PacketMine, Offhand, AutoHotbar, NetInject, FakePlayer, Chat, Commands, PopCounter | Paridad en dispositivo; la matemática pasa tests contra valores calculados con el C++ |
| 7 Herramientas | *(por escribir)* | `eclipse-tools` (port-offsets, parse-minidump/symbolize, check-so), `cargo xtask apk` (reemplaza `build_mc_apk.sh`) | Pipeline APK completo sin Python ni bash propios |
| 8 Paridad y cambio | *(por escribir)* | Pasada completa del checklist, retirar v78 como versión de uso | Checklist completo en verde |

## Orden dentro de la fase 6 (por riesgo)

Primero lo que comparte capa: `crystal_common` → `explosives` (son la base de
casi todo PvP). Después en este orden: Offhand, AutoHotbar → Surround, SelfTrap,
AutoTrap, Platform → AutoCrystal, CrystalAura, CrystalPlacer, CrystalHelper,
AntiCrystal → AutoCrystalX → PistonCrystal → AutoAnchor, AnchorHelper,
AnchorAura3, Pillar → AutoBed → PacketMine → AutoCity → KillauraR → +999Aura →
NetInject → FakePlayer → Chat, Commands, PopCounter.

## Documentos vivos

| Documento | Para qué |
|---|---|
| `docs/porting-status.md` | Estado de cada módulo |
| `docs/testing/device-checklist.md` | Prueba en dispositivo de cada módulo |
| `docs/legacy-fixes.md` | Fixes hechos en v78 que el port tiene que incluir |
| `docs/guias/portar-offsets.md` | Cómo llevar `offsets/*.toml` a otra versión del juego (lo escribe la fase 0–2, tarea 6) |
| `docs/guias/depurar-crash.md` | Receta para el próximo crash (lo escribe la fase 0–2, tarea 11) |
