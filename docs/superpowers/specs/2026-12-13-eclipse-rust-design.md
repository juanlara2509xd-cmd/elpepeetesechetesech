# Eclipse en Rust — Documento de diseño

**Fecha:** 2026-12-13
**Base:** Eclipse v78 (`Eclipse-v78.zip`, build 71, Minecraft Bedrock 1.21.111 arm64)
**Estado:** borrador para aprobación

---

## 1. Intención y por qué

Eclipse es un cliente para Minecraft Bedrock en Android: una librería nativa
(`libReverseSigma.so`) que va dentro del APK del juego, engancha funciones de
`libminecraftpe.so` y dibuja un menú ImGui encima.

**El motivo de la reescritura son los crashes.** El juego se cierra de golpe
(SIGSEGV que Breakpad se come, sin tombstone) y cada caso cuesta horas de
minidumps y simbolización (ver `legacy/docs/FIX_CRASH_SHULKER_useItemOn.md`).
El objetivo no es "C++ traducido a Rust" sino **un cliente en el que las
causas de crash que vimos no se puedan escribir, y las que queden se atrapen
antes de tumbar el juego.**

### Causas de crash encontradas en v78

| # | Causa | Ejemplo en v78 | Cómo la elimina el diseño |
|---|-------|----------------|---------------------------|
| C1 | Firma de hook escrita a mano y equivocada | `GameMode_FastBridge` con `int` en vez de `void*` → `this` truncado → SIGSEGV al abrir shulker | Firma declarada **una sola vez**, en una tabla tipada; hook y llamada a la original salen del mismo tipo (§6.2) |
| C2 | Punteros del juego usados desde otro hilo | El overlay (`Platform2`, hilo GL propio) dibuja con datos que vienen de `Actor*` capturados en el hilo del juego; algunos módulos copian con mutex, otros no | Solo el hilo del juego toca memoria del juego; el resto lee **instantáneas** de datos planos (§6.4) |
| C3 | Offsets fijos sin comprobar la versión | `offsets.h` es de 1.21.111; si el `.so` del juego es otro, todos los hooks caen en sitios aleatorios | **Guardia de versión**: si el `libminecraftpe.so` cargado no es uno conocido, no se instala ningún hook (§6.1) |
| C4 | Lecturas de campos sin validar | 186 usos de `getAbsoluteAddress`, ~32 lecturas `*(T*)(this+off)` sin chequeo de nulo ni de mapeo | Lecturas a través de `mem::read` que devuelven `Option` y nunca hacen SIGSEGV (§6.3) |
| C5 | Un bug en un módulo mata el proceso entero | Cualquier excepción/UB en un hook | Cada hook corre dentro de `catch_unwind`; si un módulo entra en pánico se desactiva solo y la llamada sigue a la original (§6.2) |

---

## 2. Objetivos, no-objetivos y anti-objetivos

### Objetivos
1. **Paridad funcional con v78** en Minecraft 1.21.111 arm64: todos los módulos,
   el menú, el ClickGUI, los botones en pantalla, keybinds, idiomas (es/en),
   temas, fondos y perfiles.
2. **Compatibilidad de configuración**: el cliente en Rust lee el
   `Eclipse.json` / `config.json` / perfiles que ya existen. Nadie pierde su config.
3. **Reemplazo directo**: el `.so` en Rust exporta los mismos símbolos JNI que
   espera el Java actual (`Platform2.*`), así que el pipeline del APK no cambia.
4. **Arquitectura anti-crash** (C1–C5) aplicada a todo, no como parche.
5. **Todo documentado en el repo**: arquitectura, cómo portar offsets, cómo
   depurar un crash, inventario de módulos y su estado.

### No-objetivos
- **armeabi-v7a, x86 y x86_64.** Solo arm64-v8a. La rama de 32 bits de v78
  tiene el mismo bug de firmas `int` y nunca se probó en serio.
- **Funciones nuevas** durante la reescritura. Primero paridad.
- **Soporte automático de otras versiones del juego.** El diseño hace que portar
  offsets sea un archivo de datos y una herramienta, pero cada versión nueva se
  verifica a mano.
- **Ofuscación de strings** (`ENCRYPT/oxorany`, `OBFUSCATE`). No se porta:
  dificulta simbolizar crashes, que es justo lo que queremos facilitar.

### Anti-objetivos (fracaso aunque "funcione")
- Un Rust lleno de `unsafe` repartido por los módulos: sería el mismo C++ con
  otra sintaxis. **Los módulos no pueden contener `unsafe`** (§6.5).
- Una versión en Rust que crashee menos solo porque hace menos cosas.
- Perder o corromper configs de usuarios.

---

## 3. Restricciones

- Corre **dentro del proceso** de `com.mojang.minecraftpe`, cargado por
  `Platform1.java` (`System.loadLibrary("ReverseSigma")`).
- Breakpad de Bedrock instala los handlers de señales: un SIGSEGV nuestro
  termina en un minidump privado, no en un tombstone.
- El juego no tiene símbolos; todas las direcciones salen de IDA.
- Llamamos funciones C++ del juego compiladas con clang/libc++ para AArch64:
  `this` va en `x0`, los `std::string`, `std::shared_ptr`, `std::vector` tienen
  el layout de libc++ y hay que replicarlo con `#[repr(C)]`.
- El overlay es un `GLSurfaceView` propio (`Platform2.java`) con GLES3, en su
  propio hilo. El render dentro del mundo (`worldrender`, `Chams`) va en el
  hilo de render del juego vía hooks de `glDrawElementsInstanced` / `eglSwapBuffers`.
- Dispositivo de referencia: POCO "rodin", Android 16 / HyperOS.
- La parte Java (`Bootstrap`, `Platform1`, `Platform2`) **tiene que seguir en
  Java**: es lo que el APK carga antes que cualquier código nativo.

---

## 4. Enfoques considerados

| | A. Reescritura desde cero (**elegido**) | B. Migración gradual dentro del `.so` actual |
|---|---|---|
| Qué es | Workspace Rust nuevo, se porta módulo a módulo y reemplaza al C++ cuando alcanza paridad | Rust enlazado como staticlib dentro del C++; se sustituye por capas |
| A favor | Arquitectura limpia sin heredar decisiones; sin frontera FFI C++↔Rust que mantener | Cada build es usable; los crashes se atacan desde el primer mes |
| En contra | Meses sin una versión Rust usable; v78 en C++ sigue siendo la versión de uso mientras tanto | Hay que mantener la frontera FFI y convivir con el C++ durante la migración |

**Elegido por el usuario: A.** Consecuencia práctica: **v78 en C++ sigue siendo
la versión que se usa** hasta que la versión Rust pase la lista de paridad
(§9). Los fixes urgentes de crash se hacen en `legacy/` y se anotan en
`docs/legacy-fixes.md` para que el port los incluya.

---

## 5. Lo que se reemplaza y por qué

| v78 (C++) | Rust | Motivo |
|---|---|---|
| Dobby / And64InlineHook / Substrate (3 motores) | **Dobby vía FFI** (`libdobby.a` prebuilt, ya probado en este juego) detrás de un crate `eclipse-hook` propio | Los crates de inline hooking en Rust para AArch64 son inmaduros; Dobby ya funciona en este dispositivo. Uno solo en vez de tres. *(Decisión mía.)* |
| KittyMemory (`MemoryPatch`) | `eclipse-hook::patch` (mprotect + escritura + restauración, con backup) | Igual de simple, sin dependencia |
| KittyScanner | `eclipse-sdk::scan` (búsqueda de patrones en secciones del ELF) | Lo usa la guardia de versión y la herramienta de portar offsets |
| ImGui C++ + backends android/opengl3 | **`dear-imgui-rs`** (bindings a Dear ImGui) + renderer GLES3 con `glow` | Conserva el aspecto del menú actual. *(Decisión mía.)* |
| glm | `glam` | Vectores/matrices, `#[repr(C)]` compatibles |
| nlohmann::json | `serde` + `serde_json` | Config tipada, con valores por defecto para claves que falten |
| ghc::filesystem | `std::fs` | — |
| stb_image + imágenes en headers (`Images/*.h`, `fondo_default.h`) | PNG en `assets/` + `include_bytes!` + crate `image` | Los headers de bytes son ilegibles y no se pueden diffear |
| `ProductSansRegular.h` | `assets/fonts/ProductSans-Regular.ttf` + `include_bytes!` | — |
| `variables.h` (564 globales) | Struct `Settings` por módulo, en un `Registry` | Fin de los globales compartidos entre hilos |
| JNI a mano | crate `jni` | — |
| `__android_log_print` | `log` + `android_logger` | — |
| Scripts Python (`port_offsets.py`, `parse_minidump.py`, `check_so.py`) | Binario `eclipse-tools` en el workspace (subcomandos) | "Todo en Rust donde sea posible"; se portan al final (fase 7) |
| Scripts bash de build/APK | `cargo xtask` | Igual, fase 7. Mientras tanto se usan los scripts de `legacy/tools/` |

**Lo que queda fuera de Rust, y por qué:**
- `Bootstrap.java`, `Platform1.java`, `Platform2.java`: los carga Android antes que el nativo.
- Dobby (C++), como librería estática enlazada.
- Dear ImGui (C++), por debajo de los bindings.
- apktool / apksigner / zipalign: herramientas externas que `xtask` invoca.

---

## 6. Arquitectura

### 6.0 Workspace

```
eclipse-rs/
├── Cargo.toml                  (workspace, profile release con panic = "unwind", debug = "line-tables-only")
├── crates/
│   ├── eclipse-mem/            lecturas/escrituras seguras de memoria del proceso
│   ├── eclipse-hook/           motor de hooks (Dobby FFI), parches, tabla tipada, catch_unwind
│   ├── eclipse-sdk/            el juego: offsets por versión, tipos opacos, llamadas tipadas, guardia de versión
│   ├── eclipse-core/           módulos, registro, settings, config, eventos, instantáneas, i18n, keybinds
│   ├── eclipse-math/           math pura: rotaciones, daño de explosiones, raycast, AABB (sin unsafe, 100% testeable en PC)
│   ├── eclipse-modules/        los módulos (sin unsafe)
│   ├── eclipse-ui/             menú, ClickGUI, temas, fondos, notificaciones, botones en pantalla (dear-imgui-rs)
│   ├── eclipse-render/         dibujo 3D: proyección, overlay, render en el mundo (worldrender/chams)
│   └── eclipse-android/        cdylib → libReverseSigma.so: JNI_OnLoad, exports JNI, arranque, crashdump
├── tools/eclipse-tools/        port-offsets, parse-minidump, check-so, symbolize
├── xtask/                      build (cargo-ndk), symbols, apk
├── java/                       Bootstrap/Platform1/Platform2 (copiados de legacy, sin cambios de API)
├── assets/                     PNG, TTF
├── offsets/1.21.111.toml       tabla de offsets + firmas
└── legacy/                     Eclipse v78 tal cual (referencia, no se compila desde aquí)
```

Dependencias permitidas entre crates (de abajo hacia arriba):
`mem → hook → sdk → core → (modules, ui, render) → android`. `math` no depende de nada.

### 6.1 Guardia de versión (C3)

Al arrancar, antes de instalar nada:
1. Localizar `libminecraftpe.so` en `/proc/self/maps` (base + ruta).
2. Leer el **GNU build-id** del ELF (nota `.note.gnu.build-id`). Si no tiene,
   hash SHA-256 de los primeros N MB de `.text`.
3. Buscar ese id en las tablas compiladas (`offsets/*.toml` → `build.rs` → `const`).
4. **Si no coincide: no se instala ningún hook ni parche.** El menú abre igual
   y muestra "Versión del juego no soportada: <id>". Cero crashes por offsets malos.

Cada `offsets/<version>.toml` declara el id esperado.

### 6.2 Hooks tipados (C1, C5)

Una sola fuente de verdad por función del juego, en `offsets/1.21.111.toml`:

```toml
[fn.GameMode_useItemOn]
rva = 0xCCC3650
sig = "fn(this: *mut GameMode, item: *mut ItemStack, pos: *const BlockPos, face: u8, click: *const Vec3, block: *const Block, is_first: bool) -> u8"
ida = "GameMode::useItemOn (client)"
```

`build.rs` de `eclipse-sdk` genera:
- un `type GameModeUseItemOnFn = unsafe extern "C" fn(...)`;
- una función `sdk::fns::game_mode_use_item_on(...)` que llama a la original;
- un descriptor de hook `hooks::GameMode_useItemOn` que **solo acepta** un
  detour con exactamente ese tipo.

Reglas que se comprueban en `build.rs` (falla la compilación si no):
- en arm64 ningún parámetro que sea `this`, puntero o referencia puede tener
  un tipo de menos de 64 bits (el bug del shulker no compila);
- cada `rva` cae dentro de `.text` del ELF de referencia (si está disponible en `offsets/elf/`).

El macro `hook!` genera el trampolín:

```rust
hook!(GameMode_useItemOn, |orig, this, item, pos, face, click, block, first| {
    modules::on_use_item_on(UseItemOn { /* datos copiados, no punteros */ });
    orig(this, item, pos, face, click, block, first)
});
```

Por dentro, cada trampolín:
1. comprueba el **interruptor global de pánico** y el interruptor de ese hook;
   si están apagados, llama a la original y vuelve;
2. ejecuta el cuerpo dentro de `std::panic::catch_unwind`;
3. si hubo pánico: registra el error con backtrace, **desactiva el hook y el
   módulo que lo causó**, avisa en el HUD, y **llama a la original** con los
   argumentos intactos;
4. cuenta llamadas y tiempo (visible en una página "Diagnóstico" del menú).

`panic = "unwind"` es obligatorio en el perfil release: con `abort`,
`catch_unwind` no sirve de nada.

### 6.3 Memoria segura (C4)

`eclipse-mem` ofrece dos niveles:

- **`mem::read::<T>(addr) -> Option<T>`**: lectura que **no puede hacer
  SIGSEGV**. Usa `process_vm_readv` sobre el propio PID: si la dirección no
  está mapeada devuelve `EFAULT` en vez de una señal. Para punteros que vienen
  del juego y no sabemos si siguen vivos.
- **`mem::Region` + lectura directa**: para lecturas en caliente
  (cientos por tick), se valida una vez que el bloque entero `[ptr, ptr+size)`
  está en una región legible del mapa (`/proc/self/maps` cacheado y refrescado
  cuando falla una búsqueda), y después se lee el struct completo de una vez.

Ninguna lectura devuelve referencias a memoria del juego: siempre **copias**
(`T: Copy` / `#[repr(C)]` plano). Así un `Actor` que se libera después no deja
nada colgando en nuestro lado.

Los campos (`Fields64` de v78) se declaran en el mismo TOML:

```toml
[field.Actor_position]
offset = 0x208
type = "StateVector"   # pos, posPrev, velocity
```

y se acceden con `actor.read(fields::Actor_position) -> Option<StateVector>`.

### 6.4 Modelo de hilos (C2)

| Hilo | Qué puede hacer |
|------|-----------------|
| **Juego** (hooks de `LocalPlayer::normalTick`, `ClientInstance::onTick`, paquetes…) | Único hilo que lee y escribe memoria del juego y llama funciones del juego. Al final de cada tick publica una `WorldSnapshot`. |
| **Overlay** (`Platform2.step`, GLSurfaceView) | Dibuja el menú y los visuales a partir de la última `WorldSnapshot`. Nunca toca punteros del juego. Las acciones del usuario (activar módulo, mandar comando) van por canal al hilo del juego. |
| **Render del juego** (hooks GL / `eglSwapBuffers`) | Dibuja geometría propia en el mundo con datos de la `WorldSnapshot`. No llama funciones del juego. |
| **UI de Android** (`MotionEventClick`, `submitText`) | Solo encola eventos. |

- `WorldSnapshot`: struct de datos planos (jugadores con id, nombre, posición,
  AABB, vida, armadura, items; cristales; bloques del ESP; cámara y matrices).
  Se publica con `arc_swap::ArcSwap` (lectura sin bloqueo).
- Comandos hacia el juego: `crossbeam_channel` acotado, se vacía al inicio de cada tick.
- Settings: cada módulo tiene su struct de settings detrás de un `RwLock`; el
  hilo del juego toma una copia al inicio del tick.
- Las entidades se identifican por **`ActorRuntimeId`**, nunca por puntero.
  Para actuar sobre una entidad, el hilo del juego la vuelve a buscar en la
  lista de ese tick.

### 6.5 Módulos

```rust
pub trait Module: Send {
    fn info(&self) -> &'static ModuleInfo;        // clave, categoría, flags (p. ej. NO_LAN), textos i18n
    fn settings(&self) -> &dyn SettingsDyn;       // serde + descriptor para dibujar la UI
    fn on_enable(&mut self, cx: &mut GameCx) {}
    fn on_disable(&mut self, cx: &mut GameCx) {}
    fn on_tick(&mut self, cx: &mut GameCx) {}     // hilo del juego
    fn on_packet_out(&mut self, cx: &mut GameCx, p: &mut OutPacket) {}
    fn on_packet_in(&mut self, cx: &mut GameCx, p: &InPacket) {}
    fn on_use_item_on(&mut self, cx: &mut GameCx, ev: &UseItemOn) {}
    fn on_attack(&mut self, cx: &mut GameCx, ev: &Attack) -> Flow { Flow::Continue }
    fn draw_overlay(&self, ui: &OverlayCx, snap: &WorldSnapshot) {}   // hilo overlay
    fn draw_world(&self, r: &mut WorldRenderCx, snap: &WorldSnapshot) {} // hilo render
}
```

- `GameCx` es la **única puerta** al juego desde un módulo: `cx.local_player()`,
  `cx.players()`, `cx.block_at(pos)`, `cx.place_block(...)`, `cx.switch_slot(...)`,
  `cx.send_auth_input(...)`… Todas devuelven `Option`/`Result`.
- `eclipse-modules` tiene `#![forbid(unsafe_code)]`. Si un módulo necesita algo
  nuevo del juego, se agrega a `eclipse-sdk` con su firma en el TOML.
- La lógica pura (rotaciones de KillauraR/+999Aura, cálculo de daño de
  cristal/ancla/cama, elección de objetivo, colocación de surround) va en
  `eclipse-math` y se prueba en PC con `cargo test`.
- `panic` (la tecla de pánico de v78) = interruptor global que desactiva todo
  y deja todos los hooks pasando directo.

### 6.6 Configuración

- Formato **compatible con v78**: mismas claves JSON (`kModules[].key`, los
  nombres de los ajustes de `storeConfig()`), mismas rutas
  (`EclipseDir()/Eclipse.json`, `/data/data/<pkg>/xal/config.json`, perfiles).
- `serde(default)` en todo: si falta una clave se usa el valor por defecto; las
  claves desconocidas se conservan al reescribir (`#[serde(flatten)] extra: Map`).
- Guardado: igual que v78 (como mucho una vez por segundo y solo si cambió),
  pero **escritura atómica** (archivo temporal + `rename`) para que un crash a
  mitad de guardado no deje un JSON roto.
- Tests con fixtures: configs reales de v78 en `crates/eclipse-core/tests/fixtures/`.

### 6.7 UI

- `dear-imgui-rs` con renderer GLES3 propio sobre `glow` (el backend
  `imgui_impl_opengl3` de v78 se reemplaza).
- Se portan pantalla por pantalla: `eclipse_ui.h` (menú principal),
  `clickgui_eclipse.h`, `theme_eclipse.h`, `backgrounds_eclipse.h`,
  `bgfilter_eclipse.h`, `screenbuttons_eclipse.h`, notificaciones, `lang_eclipse.h`.
- Los controles de cada módulo se generan desde el descriptor de sus settings
  (slider, toggle, combo, color, keybind), en vez de escribirse a mano por módulo.
- Entrada: misma cola de toques que v78 (`FlushTouchEvents`, con el retraso de
  un frame para las pestañas); texto vía `pollTextRequest`/`submitText`.

### 6.8 Exportador de crashes y diagnóstico

- Port de `crashdump_eclipse.h`: hook de `__android_log_vprint`/`__android_log_write`,
  detecta `dump path: ….dmp`, `fork` + copia a `/sdcard/...` + `chmod 0664`;
  al arrancar copia los dumps viejos.
- El `.so` de release se publica **stripped**, y `xtask` guarda **siempre** la
  versión con símbolos al lado (`target/symbols/<build>/libReverseSigma.so`) +
  el build-id. Ya no hace falta recompilar sin strip para simbolizar.
- `eclipse-tools symbolize <dump.dmp>`: parsea el minidump, desenrolla por
  cadena FP y resuelve frames del mod contra los símbolos guardados.
- Página "Diagnóstico" en el menú: hooks activos/caídos, pánicos atrapados,
  versión detectada del juego, build del mod.

---

## 7. Inventario de módulos y orden de port

Todo lo que está en `legacy/Apollon_Client_ImGui/app/src/main/jni/`. Las líneas son de v78.

| Grupo | Archivos (líneas) | Fase |
|---|---|---|
| Núcleo de juego / hooks base | `main.cpp` (1920), `hook_classes.h` (521), `hook_utils.h` (304), `offsets.h` (319), `variables.h` (2866), `Vector.h`, `RGB.h`, `safeguard_eclipse.h`, `crashdump_eclipse.h` | 1–3 |
| UI | `eclipse_ui.h` (2369), `clickgui_eclipse.h` (1162), `menu.h` (989), `menu_utils.h` (833), `theme_eclipse.h`, `backgrounds_eclipse.h`, `bgfilter_eclipse.h`, `screenbuttons_eclipse.h`, `hotkeys.h`, `lang_eclipse.h` (1236) | 3 |
| Movimiento y "patches" simples | los hooks/parches de `main.cpp` (speed, jump, gravity, nofall, water/lava, noclip, fullbright, fov, nohurtcam, fastdrop, reach…), `fly_eclipse.h`, `fly2_eclipse.h`, `viewmodel_eclipse.h`, `norender_eclipse.h` | 4 |
| Render / visuales | `draw3d_eclipse.h`, `render_extras.h`, `visuals_eclipse.h` (1098), `worldesp_eclipse.h`, `nametags_eclipse.h`, `worldrender_eclipse.h` (941), `Chams.h`, `crystalchams_eclipse.h`, `charms_eclipse.h` | 5 |
| Combate | `killaurar_eclipse.h` (1621), `plus999aura_eclipse.h` (1532), `eclipse_client.h` | 6 |
| Suite de cristales | `crystal_common_eclipse.h` (837), `autocrystal_eclipse.h`, `autocrystalx_eclipse.h` (769), `crystalaura_eclipse.h`, `crystalplacer_eclipse.h`, `crystalhelper_eclipse.h`, `anticrystal_eclipse.h`, `pistoncrystal_eclipse.h` | 6 |
| Explosivos y bloques | `explosives_eclipse.h` (962), `autoanchor_eclipse.h`, `anchoraura3_eclipse.h`, `anchorhelper_eclipse.h`, `pillar_eclipse.h`, `autobed_eclipse.h`, `autocity_eclipse.h`, `packetmine_eclipse.h`, `autotrap_eclipse.h`, `selftrap_eclipse.h`, `surround_eclipse.h`, `platform_eclipse.h` | 6 |
| Inventario | `offhand_eclipse.h`, `autohotbar_eclipse.h` | 6 |
| Red / chat / utilidades | `netinject_eclipse.h`, `fakeplayer_eclipse.h` (956), `chat_eclipse.h`, `commands_eclipse.h`, `popcounter_eclipse.h` | 6 |

El estado de cada módulo se lleva en `docs/porting-status.md` (pendiente / portado / verificado en dispositivo).

---

## 8. Fases

| Fase | Contenido | Se termina cuando |
|---|---|---|
| 0 | Repo: `legacy/` importado, workspace vacío que compila para `aarch64-linux-android`, docs base | `cargo xtask build` genera un `.so` |
| 1 | `eclipse-android`: JNI_OnLoad, logging, exports JNI vacíos de `Platform2`, crashdump, guardia de versión | El juego arranca con el `.so` Rust, el log muestra la versión detectada |
| 2 | `eclipse-mem`, `eclipse-hook`, generador de `offsets/*.toml`, primer hook real (`LocalPlayer::normalTick`) con `catch_unwind` | Un pánico provocado a propósito en el hook se atrapa, se desactiva y el juego sigue |
| 3 | `eclipse-core` (registro, settings, config compatible, snapshot, canal) + `eclipse-ui` (menú, ClickGUI, temas, idiomas, botones en pantalla) | El menú se ve como en v78 y carga una config de v78 sin perder nada |
| 4 | Movimiento y parches simples | Paridad con v78 en esos módulos (lista de §9) |
| 5 | Render/visuales (overlay + en el mundo) | Ídem |
| 6 | Combate, cristales, explosivos, inventario, red/chat | Ídem |
| 7 | `eclipse-tools` (port-offsets, symbolize, check-so) y `xtask apk` | Pipeline completo sin Python ni bash propios |
| 8 | Paridad y cambio | Pasa §9 en dispositivo; v78 queda archivado en `legacy/` |

---

## 9. Criterios de paridad y pruebas

- **PC (`cargo test`)**: `eclipse-math` completo, config (fixtures de v78 →
  carga → guarda → mismo JSON), generador de offsets (rechaza firmas con ints
  en punteros), parser de minidumps.
- **Dispositivo**: checklist en `docs/testing/device-checklist.md`, una fila
  por módulo, con el caso que crasheaba en v78 cuando lo hay (p. ej. abrir
  shulker/cofre con FastBridge y CrystalPlacer activos).
- **Prueba de humo de robustez** (fase 2 en adelante): un módulo "chaos"
  solo en debug que entra en pánico al azar en hooks; el juego no debe cerrarse.
- **Prueba de versión**: con un `libminecraftpe.so` distinto, el cliente debe
  arrancar sin hooks y mostrar el aviso.

---

## 10. Decisiones tomadas por mí (revisar)

1. Solo arm64.
2. Dobby vía FFI como único motor de hooks.
3. `dear-imgui-rs` + `glow` para conservar el aspecto del menú.
4. No portar la ofuscación de strings.
5. Config compatible con v78 y escritura atómica.
6. `process_vm_readv` para lecturas de punteros no confiables.
7. Los scripts Python/bash se portan al final (fase 7); hasta entonces se usan los de `legacy/tools/`.
8. `legacy/` se importa sin binarios pesados de terceros que no hacen falta
   para leer el código (`For_Ida_Pro/*.dll`); `libdobby.a` sí se conserva porque el
   port lo enlaza.

### Toolchain (decisión mía)

- Target `aarch64-linux-android`, API mínima 28 (la misma de `Application.mk`),
  compilado con `cargo-ndk` y el NDK r27 o posterior.
- Dobby y Dear ImGui son C++: el `.so` enlaza `c++_static` una sola vez
  (como `APP_STL := c++_static` en v78) y el crate `eclipse-android` lo declara en su `build.rs`.
- No se permite que un pánico cruce una frontera `extern "C"`: todo export JNI y
  todo trampolín de hook lleva su propio `catch_unwind` (desde Rust 1.81 un
  pánico que cruza `extern "C"` aborta el proceso, que es justo lo que queremos evitar).
- Si `process_vm_readv` estuviera bloqueado en algún dispositivo, el respaldo es
  validar contra el mapa de `/proc/self/maps` (el segundo nivel de §6.3). La
  guardia de arranque prueba cuál funciona y lo registra en el log.
- Hasta la fase 7, el `.so` de Rust se mete en el APK con
  `legacy/tools/build_mc_apk.sh`, cambiando la ruta `SO=` al artefacto de Rust.

## 11. Lo que queda para quien lo construya

- Elegir la versión exacta de `dear-imgui-rs` y escribir el renderer GLES3.
- Reconstruir los layouts de libc++ que hagan falta (`std::string`,
  `std::shared_ptr`, `std::vector`) y validarlos en dispositivo.
- Las firmas exactas de cada función de `offsets.h` (hoy muchas son `void*`
  genéricos): se sacan de IDA y del uso en v78, y se verifican en dispositivo.
- La forma concreta de `WorldSnapshot`, a medida que se portan los módulos.
