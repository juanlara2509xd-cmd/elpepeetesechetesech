# Checklist de pruebas en dispositivo

Dispositivo de referencia: POCO "rodin", Android 16 / HyperOS, arm64-v8a.
Juego: Minecraft Bedrock 1.21.111.

Captura de log para todas las pruebas:

```bash
adb logcat -G 16M && adb logcat -c
adb logcat -v time -b main,system,crash,events > captura.log
```

Cada fila: qué hacer, qué tiene que pasar, y fecha + build en que se verificó.

## Cimientos (fases 0–2)

Se completa en la Tarea 12 del plan `superpowers/plans/2026-12-13-fase-0-2-cimientos.md`.

| Prueba | Resultado esperado | Verificado (fecha, build) |
|---|---|---|
| Arranque con 1.21.111 | `juego detectado: 1.21.111`, hook de `normalTick` instalado, `tick 200` en un mundo | |
| Build `chaos` | 5 minutos de juego sin cierre; un `PanicReport` cada ~5 s | |
| Build `force-unsupported` | aviso de versión no soportada, ningún hook, juego normal | |
| Build `crash-test` | `.dmp` en `/sdcard/.../crashdumps` con permisos 0664 | |

## Módulos

Cada plan de fase 3–6 agrega aquí una sección con una fila por módulo. Si el
módulo tuvo un crash conocido en v78, la fila reproduce ese caso (por ejemplo:
abrir un shulker con FastBridge y CrystalPlacer activos).
