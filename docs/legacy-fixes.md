# Fixes hechos en v78 (C++) durante la reescritura

Mientras dura la reescritura, la versión que se usa es v78 en `legacy/`. Si se
arregla un crash o un bug ahí, se anota aquí para que el port del módulo lo incluya.

| Fecha | Build v78 | Archivo | Qué se arregló | Fase/módulo Rust que lo debe incluir | ¿Incluido? |
|---|---|---|---|---|---|
| 2026-10-24 | 44 | `main.cpp` (`GameMode_FastBridge`) | Firma con `int` en vez de punteros truncaba `this` → SIGSEGV al abrir shulker (ver `legacy/docs/FIX_CRASH_SHULKER_useItemOn.md`) | Fase 2: la regla `NarrowArg` del generador de offsets lo impide; fase 4: FastBridge | pendiente |
