# Fases 0–2: Cimientos — Plan de implementación

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Un `libReverseSigma.so` escrito en Rust que el APK actual carga sin cambios, detecta si el juego es 1.21.111, engancha `LocalPlayer::normalTick` con hooks tipados y protegidos, exporta los minidumps de Breakpad y sobrevive a pánicos dentro de los hooks.

**Architecture:** Workspace Cargo con crates en capas: `eclipse-elf` → `eclipse-mem` → `eclipse-offsets` (generador) → `eclipse-sdk` → `eclipse-hook` → `eclipse-android` (cdylib). Todo lo que se puede probar sin el juego se prueba en el PC con `cargo test`; lo demás se verifica en el dispositivo con `logcat`.

**Tech Stack:** Rust stable (edición 2021), `cargo-ndk`, NDK r27+, Dobby (`libdobby.a` prebuilt de `legacy/`), crates `libc`, `bytemuck`, `object`, `serde` + `toml`, `jni`, `log`, `android_logger`, `trybuild` (tests).

**Spec:** `docs/superpowers/specs/2026-12-13-eclipse-rust-design.md` (leer §1, §3, §6.1–6.4, §6.8 y "Toolchain").

## Global Constraints

- Rust stable ≥ 1.81 (pánico que cruza `extern "C"` = abort; por eso todo export/hook lleva su propio `catch_unwind`). Edición 2021.
- Target único: `aarch64-linux-android`, API mínima 28. Ningún código para armv7/x86.
- El artefacto se llama exactamente `libReverseSigma.so` (`[lib] name = "ReverseSigma"`, `crate-type = ["cdylib"]`).
- Perfil release: `panic = "unwind"`, `debug = "line-tables-only"`, `lto = "thin"`. Nunca `panic = "abort"`.
- Enlazar con `-Wl,--build-id=sha1` para el target android (en `.cargo/config.toml`).
- Tag de log: `Eclipse`.
- Ningún `unwrap()`/`expect()` en código que corra dentro de un hook o un export JNI.
- Rutas de crashdumps (copiadas de `legacy/.../jni/crashdump_eclipse.h:17-18`):
  origen `/data/user/0/com.mojang.minecraftpe/crash/`, destino
  `/sdcard/Android/data/com.mojang.minecraftpe/files/games/com.mojang/crashdumps`.
- Comentarios y docs en español, como el resto del proyecto. Identificadores en inglés.
- Cada tarea termina con `cargo test --workspace` en verde y `cargo clippy --workspace -- -D warnings` limpio en el host.

## Review Focus

1. **El juego todavía no cargó `libminecraftpe.so` cuando corre `JNI_OnLoad`** → el arranque espera con pausas de 100 ms hasta 60 s, sin bucle activo (v78 hace busy-loop en `main.cpp:1574`) y, si se agota, registra el timeout y no engancha nada. Test: Tarea 12, `wait_for_module_*`.
2. **`libminecraftpe.so` sin nota de build-id** → se identifica por SHA-256 del primer segmento ejecutable; nunca se asume "soportado". Test: Tarea 2 `text_hash_*` y Tarea 8 `detect_without_build_id_uses_text_hash`.
3. **Un hook entra en pánico muchas veces seguidas** → el primer pánico lo desactiva, las llamadas siguientes van directo a la original sin volver a ejecutar el cuerpo, y los contadores lo reflejan. Test: Tarea 9 `after_panic_calls_go_straight_to_original`.
4. **Java llama a `step()`/`getWindowRect()` antes de `init()`** → valores seguros (`"0|0|0|0"`, nada dibujado), nunca un pánico. Test: Tarea 12 `window_rect_default_before_init`.
5. **Mensaje de Breakpad con `.dmp` en el argumento y no en el formato, con espacios o salto de línea al final** (lección 3 de `legacy/docs/FIX_CRASH_SHULKER_useItemOn.md`) → se extrae la ruta igual. Test: Tarea 11 `extract_dump_path_*`.

---

## Mapa de archivos

```
Cargo.toml                         workspace + perfiles
rust-toolchain.toml                stable + target aarch64-linux-android
.cargo/config.toml                 alias xtask, rustflags build-id
.gitignore                         target/, dist/
buildcount.txt                     contador de builds (empieza en 1)
third_party/dobby/arm64-v8a/libdobby.a   copiado de legacy/
java/com/mojang/minecraftpe/platforms/*.java   copiados de legacy/ sin cambios
offsets/1.21.111.toml              tabla de la versión soportada
crates/eclipse-elf/                build-id y hash de texto, desde archivo y desde memoria
crates/eclipse-mem/                maps, lectura segura, parches
crates/eclipse-offsets/            parser + validador + generador de offsets/*.toml
crates/eclipse-sdk/                tipos del juego, tablas generadas, detección de versión
crates/eclipse-hook/               HookSlot, guarded, define_hook!, instalación con Dobby
crates/eclipse-android/            cdylib: JNI, arranque, crashdump
xtask/                             build, build-id, check-exports
docs/guias/portar-offsets.md
docs/guias/depurar-crash.md
```

---

### Task 1: Workspace y toolchain

**Files:**
- Create: `Cargo.toml`, `rust-toolchain.toml`, `.cargo/config.toml`, `.gitignore`, `buildcount.txt`
- Create: `crates/eclipse-android/Cargo.toml`, `crates/eclipse-android/src/lib.rs`
- Create: `xtask/Cargo.toml`, `xtask/src/main.rs`

**Interfaces:**
- Produces: workspace con miembros `crates/*` y `xtask`; alias `cargo xtask` = `cargo run -p xtask --`.

- [ ] **Step 1: Crear el workspace** con `resolver = "2"`, `members = ["crates/*", "xtask"]`, `[workspace.dependencies]` para las crates del Tech Stack, y el perfil release de Global Constraints.
- [ ] **Step 2: `rust-toolchain.toml`**: `channel = "stable"`, `targets = ["aarch64-linux-android"]`.
- [ ] **Step 3: `.cargo/config.toml`**: `[alias] xtask = "run -p xtask --"` y `[target.aarch64-linux-android] rustflags = ["-C", "link-arg=-Wl,--build-id=sha1"]`.
- [ ] **Step 4: `eclipse-android`** con `[lib] name = "ReverseSigma"`, `crate-type = ["cdylib", "rlib"]` (rlib para poder testear en el host) y un `lib.rs` con `//! Punto de entrada de Eclipse en Android.` y `#![allow(non_snake_case)]` (el nombre de la lib lo fija el Java, no se puede cambiar).
- [ ] **Step 5: `xtask`** con un `main` que imprime los subcomandos (`build`, `build-id`, `check-exports`) y sale con código 2 si no reconoce el argumento.
- [ ] **Step 6: Verificar host**

Run: `cargo check --workspace`
Expected: termina sin errores.

- [ ] **Step 7: Verificar Android**

Run: `cargo ndk -t arm64-v8a -P 28 build -p eclipse-android --release`
Expected: existe `target/aarch64-linux-android/release/libReverseSigma.so`.

- [ ] **Step 8: Commit**

```bash
git add Cargo.toml rust-toolchain.toml .cargo .gitignore buildcount.txt crates xtask
git commit -m "build: workspace Rust y toolchain para aarch64-linux-android"
```

---

### Task 2: `eclipse-elf` — identidad de un ELF

**Files:**
- Create: `crates/eclipse-elf/Cargo.toml`, `crates/eclipse-elf/src/lib.rs`, `crates/eclipse-elf/src/test_support.rs`
- Test: `crates/eclipse-elf/tests/identity.rs`

**Interfaces:**
- Produces:
  - `pub fn build_id_from_file(elf: &[u8]) -> Option<Vec<u8>>`
  - `pub fn text_sha256_from_file(elf: &[u8], limit: usize) -> Option<[u8; 32]>`
  - `pub fn build_id_from_memory(base: usize, read: &dyn Fn(usize, usize) -> Option<Vec<u8>>) -> Option<Vec<u8>>`
  - `pub fn text_sha256_from_memory(base: usize, read: &dyn Fn(usize, usize) -> Option<Vec<u8>>, limit: usize) -> Option<[u8; 32]>`
  - `pub fn game_id_string(build_id: Option<&[u8]>, text_hash: Option<&[u8; 32]>) -> Option<String>` → `"build-id:<hex>"` si hay build-id, si no `"text-sha256:<hex>"`, hex en minúsculas.
  - `pub const TEXT_HASH_LIMIT: usize = 4 * 1024 * 1024;`
  - feature `test-support`: `pub fn synth_elf(build_id: Option<&[u8]>, text: &[u8]) -> Vec<u8>` (ELF64 little-endian mínimo: un `PT_LOAD` R+X con `text`, y si hay build-id un `PT_NOTE` + sección `.note.gnu.build-id`; se puede armar a mano o con `object::write`).

"Primer segmento ejecutable" = el primer `PT_LOAD` con `PF_X`. En archivo se lee desde su `p_offset`; en memoria desde `base + p_vaddr - min_vaddr_de_los_PT_LOAD`. Se hashean `min(p_filesz, limit)` bytes. La nota GNU: `namesz`, `descsz`, `type == 3`, nombre `"GNU\0"`, campos alineados a 4.

- [ ] **Step 1: Write the failing tests**

```rust
use eclipse_elf::*;
use eclipse_elf::test_support::synth_elf;

#[test] fn build_id_from_file_reads_note() {
    let elf = synth_elf(Some(&[0xde, 0xad, 0xbe, 0xef]), &[0x1f; 64]);
    assert_eq!(build_id_from_file(&elf), Some(vec![0xde, 0xad, 0xbe, 0xef]));
}
#[test] fn build_id_absent_is_none() {
    assert_eq!(build_id_from_file(&synth_elf(None, &[0x1f; 64])), None);
}
#[test] fn memory_and_file_agree() {
    let elf = synth_elf(Some(&[1, 2, 3]), &[7; 300]);
    let base = 0x7000_0000usize;
    let read = |a: usize, n: usize| elf.get(a - base..a - base + n).map(|s| s.to_vec());
    assert_eq!(build_id_from_memory(base, &read), build_id_from_file(&elf));
    assert_eq!(text_sha256_from_memory(base, &read, TEXT_HASH_LIMIT),
               text_sha256_from_file(&elf, TEXT_HASH_LIMIT));
}
#[test] fn text_hash_changes_with_text() {
    let a = text_sha256_from_file(&synth_elf(None, &[1; 64]), TEXT_HASH_LIMIT);
    let b = text_sha256_from_file(&synth_elf(None, &[2; 64]), TEXT_HASH_LIMIT);
    assert!(a.is_some() && a != b);
}
#[test] fn text_hash_respects_limit() {
    let mut t = vec![5u8; 128]; let a = text_sha256_from_file(&synth_elf(None, &t), 64);
    t[100] = 9;                 let b = text_sha256_from_file(&synth_elf(None, &t), 64);
    assert_eq!(a, b);
}
#[test] fn game_id_prefers_build_id() {
    assert_eq!(game_id_string(Some(&[0xab, 0x01]), Some(&[0; 32])).as_deref(), Some("build-id:ab01"));
    assert!(game_id_string(None, Some(&[0; 32])).unwrap().starts_with("text-sha256:0000"));
    assert_eq!(game_id_string(None, None), None);
}
#[test] fn garbage_is_none() {
    assert_eq!(build_id_from_file(b"not an elf"), None);
    assert_eq!(text_sha256_from_file(&[], TEXT_HASH_LIMIT), None);
}
```

- [ ] **Step 2: Run tests to verify they fail**

Run: `cargo test -p eclipse-elf --features test-support`
Expected: FAIL (funciones no definidas).

- [ ] **Step 3: Implementar las funciones de Interfaces** en `src/lib.rs` (parseo a mano de cabecera, program headers y section headers con `u64::from_le_bytes`; SHA-256 con la crate `sha2`). Ninguna función hace `panic` con entrada corrupta: todo índice fuera de rango → `None`.
- [ ] **Step 4: Run tests to verify they pass**

Run: `cargo test -p eclipse-elf --features test-support`
Expected: PASS (7 tests).

- [ ] **Step 5: Commit**

```bash
git add crates/eclipse-elf Cargo.toml
git commit -m "feat(elf): build-id y hash del segmento ejecutable desde archivo y memoria"
```

---

### Task 3: `cargo xtask build` y `build-id`

**Files:**
- Modify: `xtask/src/main.rs`
- Create: `xtask/src/build.rs`, `xtask/src/ndk.rs`
- Modify: `crates/eclipse-android/src/lib.rs` (constantes de build)

**Interfaces:**
- Consumes: `eclipse_elf::build_id_from_file`, `game_id_string`, `text_sha256_from_file` (Tarea 2).
- Produces:
  - `cargo xtask build [--dev] [--features <lista>]` → `dist/arm64-v8a/libReverseSigma.so` (stripped) y `target/symbols/<build-id-hex>/libReverseSigma.so` (con símbolos).
  - `cargo xtask build-id <ruta-elf>` → imprime una línea con `game_id_string(...)`.
  - En `eclipse-android`: `pub const BUILD: &str = env!("ECLIPSE_BUILD")` y `pub const BUILD_DATE: &str = env!("ECLIPSE_BUILD_DATE")`, con valores `"0"` / `"dev"` cuando se compila sin xtask (usar `option_env!` + `match`).
  - `fn find_llvm_strip() -> Result<PathBuf, String>` en `ndk.rs`: `$ANDROID_NDK_HOME`, si no `$ANDROID_NDK_ROOT`, si no el NDK más nuevo en `$ANDROID_HOME/ndk/*`; ejecutable `toolchains/llvm/prebuilt/*/bin/llvm-strip`.

Flujo de `build`: leer `buildcount.txt`, sumarle 1 y guardarlo **solo si la compilación termina bien**; ejecutar `cargo ndk -t arm64-v8a -P 28 build -p eclipse-android [--release] [--features ...]` con `ECLIPSE_BUILD` y `ECLIPSE_BUILD_DATE` (AAAA-MM-DD) en el entorno; leer el build-id del `.so`; copiar sin strip a `target/symbols/<hex>/`; `llvm-strip --strip-all` a `dist/arm64-v8a/`; comprobar que el build-id del stripped es el mismo (si no, error). Imprimir build, build-id y rutas.

- [ ] **Step 1: Write the failing test** en `xtask/src/build.rs`:

```rust
#[test] fn next_build_number_parses_and_increments() {
    assert_eq!(next_build_number("71\n"), Ok(72));
    assert!(next_build_number("abc").is_err());
}
```

- [ ] **Step 2: Run** `cargo test -p xtask` → FAIL.
- [ ] **Step 3: Implementar** `fn next_build_number(contents: &str) -> Result<u32, String>` y el flujo descrito arriba.
- [ ] **Step 4: Run** `cargo test -p xtask` → PASS.
- [ ] **Step 5: Verificar en real**

Run: `cargo xtask build && cargo xtask build-id dist/arm64-v8a/libReverseSigma.so && file dist/arm64-v8a/libReverseSigma.so`
Expected: la línea `build-id:<hex>` coincide con el nombre de la carpeta en `target/symbols/`; `file` dice `stripped`.

- [ ] **Step 6: Commit**

```bash
git add xtask crates/eclipse-android buildcount.txt
git commit -m "build(xtask): build con símbolos guardados aparte y comando build-id"
```

---

### Task 4: `eclipse-mem` — mapa de memoria

**Files:**
- Create: `crates/eclipse-mem/Cargo.toml`, `crates/eclipse-mem/src/lib.rs`, `crates/eclipse-mem/src/maps.rs`
- Test: `crates/eclipse-mem/tests/maps.rs`

**Interfaces:**
- Produces:
  - `pub struct Perms { pub read: bool, pub write: bool, pub exec: bool }`
  - `pub struct MapRegion { pub start: usize, pub end: usize, pub perms: Perms, pub offset: u64, pub path: Option<String> }`
  - `pub struct Maps` con `pub fn parse(text: &str) -> Maps`, `pub fn current() -> std::io::Result<Maps>`, `pub fn regions(&self) -> &[MapRegion]`, `pub fn module_base(&self, file_name: &str) -> Option<usize>` (el `start` más bajo cuya ruta termina en `/<file_name>`), `pub fn region_at(&self, addr: usize) -> Option<&MapRegion>`, `pub fn is_readable(&self, addr: usize, len: usize) -> bool` (el rango puede cruzar regiones contiguas, todas legibles; `len == 0` o desborde → `false`).

- [ ] **Step 1: Write the failing tests**

```rust
const SAMPLE: &str = "\
7000000000-7000100000 r--p 00000000 fd:00 123 /data/app/x/lib/arm64/libminecraftpe.so
7000100000-7000900000 r-xp 00100000 fd:00 123 /data/app/x/lib/arm64/libminecraftpe.so
7000900000-7000a00000 rw-p 00900000 fd:00 123 /data/app/x/lib/arm64/libminecraftpe.so
7100000000-7100001000 ---p 00000000 00:00 0
7200000000-7200001000 rw-p 00000000 00:00 0 [anon:scudo]
";
#[test] fn parses_regions_and_paths() {
    let m = eclipse_mem::Maps::parse(SAMPLE);
    assert_eq!(m.regions().len(), 5);
    assert!(m.regions()[1].perms.exec);
    assert_eq!(m.regions()[3].path, None);
    assert_eq!(m.regions()[4].path.as_deref(), Some("[anon:scudo]"));
}
#[test] fn module_base_is_lowest_start() {
    assert_eq!(eclipse_mem::Maps::parse(SAMPLE).module_base("libminecraftpe.so"), Some(0x7000000000));
    assert_eq!(eclipse_mem::Maps::parse(SAMPLE).module_base("minecraftpe.so"), None);
}
#[test] fn readable_spans_contiguous_regions() {
    let m = eclipse_mem::Maps::parse(SAMPLE);
    assert!(m.is_readable(0x70000ffff0, 0x20));
    assert!(!m.is_readable(0x7100000000, 1));      // ---p
    assert!(!m.is_readable(0x7000a00000 - 4, 8));  // se sale del mapa
    assert!(!m.is_readable(0x7200000000, 0));
    assert!(!m.is_readable(usize::MAX - 2, 8));
}
#[test] fn ignores_malformed_lines() {
    assert_eq!(eclipse_mem::Maps::parse("basura\n\n7-8 r--p").regions().len(), 0);
}
#[test] fn current_has_our_own_code() {
    let m = eclipse_mem::Maps::current().unwrap();
    let f = current_has_our_own_code as usize;
    assert!(m.region_at(f).unwrap().perms.exec);
}
```

- [ ] **Step 2: Run** `cargo test -p eclipse-mem` → FAIL.
- [ ] **Step 3: Implementar** `maps.rs` según Interfaces (rutas con espacios: todo lo que sigue al 5.º campo, recortado).
- [ ] **Step 4: Run** `cargo test -p eclipse-mem` → PASS.
- [ ] **Step 5: Commit** `git commit -m "feat(mem): parser de /proc/self/maps"`

---

### Task 5: `eclipse-mem` — lectura que no puede hacer SIGSEGV

**Files:**
- Create: `crates/eclipse-mem/src/read.rs`
- Test: `crates/eclipse-mem/tests/read.rs`

**Interfaces:**
- Consumes: `Maps` (Tarea 4).
- Produces:
  - `pub enum Strategy { VmReadv, MapsCheck }`
  - `pub fn strategy() -> Strategy` — se decide una vez (`OnceLock`): se prueba `process_vm_readv(getpid(), …)` sobre una variable local; si devuelve error (`ENOSYS`, `EPERM`) → `MapsCheck`. Se registra con `log::info!`.
  - `pub fn read<T: bytemuck::Pod>(addr: usize) -> Option<T>`
  - `pub fn read_bytes(addr: usize, len: usize) -> Option<Vec<u8>>`
  - `pub fn read_ptr(addr: usize) -> Option<usize>` — lee un `usize`; `0` → `None`.
  - `pub fn read_with<T: bytemuck::Pod>(s: Strategy, addr: usize) -> Option<T>` (para tests y diagnóstico).
- `MapsCheck`: `Maps` cacheado en `RwLock`; si `is_readable` falla y el cache tiene más de 100 ms, se refresca una vez y se vuelve a comprobar; luego `ptr::read_unaligned`.
- Lectura parcial de `process_vm_readv` (menos bytes que los pedidos) → `None`.

- [ ] **Step 1: Write the failing tests**

```rust
use eclipse_mem::*;
#[test] fn reads_local_value_both_strategies() {
    let v: u64 = 0x1122_3344_5566_7788; let a = &v as *const u64 as usize;
    assert_eq!(read_with::<u64>(Strategy::VmReadv, a), Some(v));
    assert_eq!(read_with::<u64>(Strategy::MapsCheck, a), Some(v));
}
#[test] fn null_and_low_addresses_are_none() {
    for s in [Strategy::VmReadv, Strategy::MapsCheck] {
        assert_eq!(read_with::<u64>(s, 0), None);
        assert_eq!(read_with::<u64>(s, 16), None);
    }
}
#[test] fn unmapped_page_is_none() {
    let page = unsafe { libc::mmap(std::ptr::null_mut(), 4096, libc::PROT_READ | libc::PROT_WRITE,
        libc::MAP_PRIVATE | libc::MAP_ANONYMOUS, -1, 0) } as usize;
    unsafe { libc::munmap(page as *mut _, 4096) };
    assert_eq!(read_with::<u32>(Strategy::VmReadv, page), None);
    assert_eq!(read_with::<u32>(Strategy::MapsCheck, page), None);
}
#[test] fn read_bytes_crossing_into_unmapped_is_none() {
    let p = unsafe { libc::mmap(std::ptr::null_mut(), 8192, libc::PROT_READ | libc::PROT_WRITE,
        libc::MAP_PRIVATE | libc::MAP_ANONYMOUS, -1, 0) } as usize;
    unsafe { libc::munmap((p + 4096) as *mut _, 4096) };
    assert!(read_bytes(p + 4090, 4).is_some());
    assert_eq!(read_bytes(p + 4090, 16), None);
}
#[test] fn read_ptr_rejects_null() {
    let z: usize = 0; assert_eq!(read_ptr(&z as *const _ as usize), None);
}
```

- [ ] **Step 2: Run** `cargo test -p eclipse-mem` → FAIL.
- [ ] **Step 3: Implementar** `read.rs` según Interfaces.
- [ ] **Step 4: Run** `cargo test -p eclipse-mem` → PASS.
- [ ] **Step 5: Commit** `git commit -m "feat(mem): lectura segura con process_vm_readv y respaldo por mapa"`

---

### Task 6: `eclipse-mem` — parches de bytes

**Files:**
- Create: `crates/eclipse-mem/src/patch.rs`
- Test: `crates/eclipse-mem/tests/patch.rs`

**Interfaces:**
- Produces:
  - `pub enum PatchError { Unmapped, Protect(i32) }`
  - `pub struct Patch { addr: usize, original: Vec<u8> }` con `pub fn addr(&self) -> usize`
  - `pub unsafe fn Patch::apply(addr: usize, bytes: &[u8]) -> Result<Patch, PatchError>`
  - `pub unsafe fn Patch::restore(self) -> Result<(), PatchError>`
- `apply`: comprueba legibilidad con `Maps::current()`, guarda los bytes originales, pone RWX en **todas** las páginas que toca `[addr, addr+len)`, escribe, devuelve cada página a los permisos que tenía según el mapa, y limpia la caché de instrucciones (`__clear_cache` en aarch64; nada en x86_64).

- [ ] **Step 1: Write the failing test**

```rust
#[test] fn patch_across_page_boundary_and_restore() {
    use eclipse_mem::{Maps, Patch};
    let p = unsafe { libc::mmap(std::ptr::null_mut(), 8192, libc::PROT_READ,
        libc::MAP_PRIVATE | libc::MAP_ANONYMOUS, -1, 0) } as usize;
    let at = p + 4096 - 4;
    let patch = unsafe { Patch::apply(at, &[1, 2, 3, 4, 5, 6, 7, 8]) }.unwrap();
    assert_eq!(unsafe { std::slice::from_raw_parts(at as *const u8, 8) }, &[1, 2, 3, 4, 5, 6, 7, 8]);
    let m = Maps::current().unwrap();
    assert!(!m.region_at(p).unwrap().perms.write && !m.region_at(p + 4096).unwrap().perms.write);
    unsafe { patch.restore() }.unwrap();
    assert_eq!(unsafe { std::slice::from_raw_parts(at as *const u8, 8) }, &[0; 8]);
}
#[test] fn patch_unmapped_fails() {
    assert!(matches!(unsafe { eclipse_mem::Patch::apply(16, &[0]) }, Err(eclipse_mem::PatchError::Unmapped)));
}
```

- [ ] **Step 2: Run** `cargo test -p eclipse-mem --test patch` → FAIL.
- [ ] **Step 3: Implementar** `patch.rs`.
- [ ] **Step 4: Run** `cargo test -p eclipse-mem` → PASS.
- [ ] **Step 5: Commit** `git commit -m "feat(mem): parches con backup y restauración de permisos"`

---

### Task 7: `eclipse-offsets` — formato, validación y generador

**Files:**
- Create: `crates/eclipse-offsets/Cargo.toml`, `src/lib.rs`, `src/model.rs`, `src/validate.rs`, `src/generate.rs`
- Test: `crates/eclipse-offsets/tests/offsets.rs`, `crates/eclipse-offsets/tests/fixtures/{ok.toml,shulker_bad.toml,method_without_this.toml}`
- Create: `docs/guias/portar-offsets.md`

**Interfaces:**
- Formato TOML (este es el contrato; `docs/guias/portar-offsets.md` lo documenta con este mismo ejemplo):

```toml
version = "1.21.111"
game_id = "build-id:<hex>"            # o "text-sha256:<hex>"

[fn.LocalPlayer_normalTick]
rva = 0x6BEDA24
ida = "LocalPlayer::normalTick"
kind = "method"                       # "method" | "free"
args = [["this", "*mut LocalPlayer"]]
ret = "()"
narrow_ok = []                        # args de menos de 64 bits puestos a propósito

[field.Actor_position]
offset = 0x208
ty = "StateVector"
ida = "Actor::getPosition"
```

- Produces:
  - `pub struct Table { pub version: String, pub game_id: String, pub fns: BTreeMap<String, FnEntry>, pub fields: BTreeMap<String, FieldEntry> }`
  - `pub struct FnEntry { pub rva: u64, pub ida: String, pub kind: FnKind, pub args: Vec<(String, String)>, pub ret: String, pub narrow_ok: Vec<String> }`
  - `pub enum FnKind { Method, Free }`; `pub struct FieldEntry { pub offset: u64, pub ty: String, pub ida: String }`
  - `pub fn parse(text: &str) -> Result<Table, OffsetsError>`
  - `pub fn validate(t: &Table) -> Result<(), Vec<OffsetsError>>`
  - `pub fn generate(t: &Table) -> String`
  - `pub enum OffsetsError { Toml(String), MethodWithoutThis { func: String }, ThisNotPointer { func: String }, NarrowArg { func: String, arg: String, ty: String }, BadType { func: String, ty: String }, BadIdent(String), BadGameId(String), DuplicateRva { a: String, b: String } }` con `Display` en español que nombra función y argumento.
- Reglas de `validate`:
  1. `kind = "method"` → el primer arg se llama `this` y su tipo empieza por `*mut ` o `*const ` (si no, `MethodWithoutThis` / `ThisNotPointer`).
  2. Args de tipo `u8 i8 u16 i16 u32 i32 bool` que no estén en `narrow_ok` → `NarrowArg`. **Esto hace que el bug del shulker no compile.**
  3. Tipos permitidos: `*mut X`, `*const X` (X identificador), `u8 i8 u16 i16 u32 i32 u64 i64 usize isize f32 f64 bool`; `ret` además `()`. Otro → `BadType`.
  4. Nombres de fn/field/arg son identificadores Rust válidos → si no, `BadIdent`.
  5. `game_id` empieza por `build-id:` o `text-sha256:` seguido de hex en minúsculas no vacío → si no, `BadGameId`.
  6. Dos fns con la misma `rva` → `DuplicateRva`.
  Se devuelven **todos** los errores, no solo el primero.
- `generate` emite (los tipos se resuelven con `use crate::types::*;`):

```rust
pub const VERSION: &str = "1.21.111";
pub const GAME_ID: &str = "build-id:…";
pub mod fns {
    use crate::types::*;
    pub type LocalPlayer_normalTick = unsafe extern "C" fn(this: *mut LocalPlayer);
    pub const LocalPlayer_normalTick_RVA: usize = 0x6beda24;
}
pub mod fields {
    use crate::types::*;
    pub const Actor_position: crate::Field<StateVector> = crate::Field::new(0x208);
}
pub const FN_TABLE: &[(&str, usize)] = &[("LocalPlayer_normalTick", 0x6beda24)];
```
  (con `#[allow(non_camel_case_types, non_upper_case_globals)]` en cada módulo).

- [ ] **Step 1: Escribir los fixtures.** `shulker_bad.toml` reproduce los argumentos enteros de la firma rota de v78 (`main.cpp`, builds 41–43; aquí con `this` ya como puntero para aislar la regla 2): `GameMode_useItemOn`, `kind = "method"`, args `this: *mut GameMode`, `a2: *mut ItemStack`, `a3: *const i32`, `a4: i32`, `a5: i32`, `a6: i32`, `a7: i32`, `narrow_ok = []`. `method_without_this.toml`: un método cuyo primer arg es `a1: i32`.
- [ ] **Step 2: Write the failing tests**

```rust
use eclipse_offsets::*;
fn load(n: &str) -> Table { parse(&std::fs::read_to_string(format!("tests/fixtures/{n}")).unwrap()).unwrap() }

#[test] fn ok_table_validates() { assert!(validate(&load("ok.toml")).is_ok()); }
#[test] fn shulker_bug_is_rejected() {
    let errs = validate(&load("shulker_bad.toml")).unwrap_err();
    let narrow: Vec<_> = errs.iter().filter_map(|e| match e { OffsetsError::NarrowArg { arg, .. } => Some(arg.as_str()), _ => None }).collect();
    assert_eq!(narrow, ["a4", "a5", "a6", "a7"]);
}
#[test] fn method_needs_pointer_this() {
    assert!(matches!(validate(&load("method_without_this.toml")).unwrap_err()[0], OffsetsError::MethodWithoutThis { .. }));
}
#[test] fn narrow_ok_allows_intentional_narrow_args() {
    let mut t = load("shulker_bad.toml");
    t.fns.get_mut("GameMode_useItemOn").unwrap().narrow_ok = vec!["a4".into(), "a5".into(), "a6".into(), "a7".into()];
    assert!(validate(&t).is_ok());
}
#[test] fn bad_game_id_and_duplicate_rva() {
    let mut t = load("ok.toml"); t.game_id = "1.21.111".into();
    let dup = t.fns.values().next().unwrap().clone(); t.fns.insert("Otra".into(), dup);
    let errs = validate(&t).unwrap_err();
    assert!(errs.iter().any(|e| matches!(e, OffsetsError::BadGameId(_))));
    assert!(errs.iter().any(|e| matches!(e, OffsetsError::DuplicateRva { .. })));
}
#[test] fn generate_emits_types_and_rvas() {
    let src = generate(&load("ok.toml"));
    assert!(src.contains("pub type LocalPlayer_normalTick = unsafe extern \"C\" fn(this: *mut LocalPlayer);"));
    assert!(src.contains("pub const LocalPlayer_normalTick_RVA: usize = 0x6beda24;"));
    assert!(src.contains("crate::Field::new(0x208)"));
}
```

- [ ] **Step 3: Run** `cargo test -p eclipse-offsets` → FAIL.
- [ ] **Step 4: Implementar** `model.rs` (serde), `validate.rs`, `generate.rs`.
- [ ] **Step 5: Run** `cargo test -p eclipse-offsets` → PASS (6 tests).
- [ ] **Step 6: Escribir `docs/guias/portar-offsets.md`**: el formato (el ejemplo de arriba), las 6 reglas con el ejemplo del shulker, cómo sacar `game_id` (`cargo xtask build-id <libminecraftpe.so>`), y cómo usar `legacy/tools/port_offsets.py` hasta que exista `eclipse-tools port-offsets` (fase 7).
- [ ] **Step 7: Commit** `git commit -m "feat(offsets): formato TOML de offsets, validación de firmas y generador"`

---

### Task 8: `eclipse-sdk` — tabla 1.21.111 y guardia de versión

**Files:**
- Create: `offsets/1.21.111.toml`
- Create: `crates/eclipse-sdk/Cargo.toml`, `build.rs`, `src/lib.rs`, `src/types.rs`, `src/field.rs`, `src/detect.rs`
- Test: `crates/eclipse-sdk/tests/detect.rs`

**Interfaces:**
- Consumes: `eclipse_offsets::{parse, validate, generate}` (build-dependency), `eclipse_elf::*`, `eclipse_mem::Maps`.
- Produces:
  - `types.rs`: tipos opacos `#[repr(C)] pub struct X { _p: [u8; 0] }` para `LocalPlayer, Actor, Mob, Player, GameMode, ItemStack, Block, BlockSource, Level, ClientInstance`; datos planos `#[derive(Clone, Copy, Debug, PartialEq, bytemuck::Pod, bytemuck::Zeroable)] #[repr(C)]` `Vec3 { x: f32, y: f32, z: f32 }`, `BlockPos { x: i32, y: i32, z: i32 }`, `StateVector { pos: Vec3, pos_prev: Vec3, velocity: Vec3 }` (layout de `legacy/.../fly_eclipse.h`).
  - `field.rs`: `pub struct Field<T> { offset: usize, _t: PhantomData<T> }`, `pub const fn new(offset: usize) -> Self`, `pub fn read(&self, object: usize) -> Option<T>` (vía `eclipse_mem::read`; `object == 0` → `None`).
  - `pub struct GameTable { pub version: &'static str, pub game_id: &'static str, pub fns: &'static [(&'static str, usize)] }`
  - `pub static TABLES: &[GameTable]` (vacío si la feature `force-unsupported` está activa).
  - `pub mod v1_21_111` (contenido generado: `fns`, `fields`, `VERSION`, `GAME_ID`, `FN_TABLE`).
  - `pub enum Detection { NotLoaded, Supported { version: &'static str, base: usize }, Unsupported { game_id: String } }`
  - `pub fn detect(maps: &Maps, tables: &[GameTable], read: &dyn Fn(usize, usize) -> Option<Vec<u8>>) -> Detection` — `module_base("libminecraftpe.so")`; id con `build_id_from_memory`, y si no hay, `text_sha256_from_memory(…, TEXT_HASH_LIMIT)`; `game_id_string`; buscar en `tables`. Si no se puede calcular ningún id → `Unsupported { game_id: "desconocido" }`.
  - `pub struct Game { pub base: usize, pub version: &'static str }` con `pub fn addr(&self, rva: usize) -> usize`; `pub fn set_game(g: Game) -> bool` y `pub fn game() -> Option<&'static Game>` sobre un `OnceLock`.
- `build.rs`: lee todos los `offsets/*.toml` del repo (ruta desde `CARGO_MANIFEST_DIR/../../offsets`), `validate` → si hay errores, imprime cada uno con `cargo:warning=` y hace `panic!` (la compilación falla); escribe `OUT_DIR/v<version con _>.rs`; `cargo:rerun-if-changed` por archivo.

- [ ] **Step 1: Sacar el id del juego.** Con el APK de 1.21.111 que usa v78:

```bash
unzip -p "Minecraft 1.21.111.apk" lib/arm64-v8a/libminecraftpe.so > /tmp/libminecraftpe-1.21.111.so
cargo xtask build-id /tmp/libminecraftpe-1.21.111.so
```
Expected: una línea `build-id:…` o `text-sha256:…`. **Si no hay APK a mano, parar y pedírselo al usuario**; no inventar el valor.

- [ ] **Step 2: Escribir `offsets/1.21.111.toml`** con ese `game_id` y estas entradas (valores de `legacy/.../jni/offsets.h`):
  - `LocalPlayer_normalTick`: rva `0x6BEDA24`, method, args `[["this","*mut LocalPlayer"]]`, ret `()`.
  - `GameMode_useItemOn`: rva `0xCCC3650`, method, args `this: *mut GameMode`, `item: *mut ItemStack`, `pos: *const BlockPos`, `a4: usize`, `a5: usize`, `block: *const Block`, `a7: usize`, ret `u32` (firma corregida del build 44; no se engancha en esta fase).
  - `BlockSource_getBlock`: rva `0xCEE4E74`, method, args `this: *const BlockSource`, `pos: *const BlockPos`, ret `*const Block`.
  - field `Actor_position`: offset `0x208`, ty `StateVector`.
- [ ] **Step 3: Write the failing tests** (usan `eclipse_elf::test_support::synth_elf` como dev-dependency con la feature `test-support`):

```rust
use eclipse_sdk::*; use eclipse_mem::Maps;
const BASE: usize = 0x7000_0000;
fn maps() -> Maps { Maps::parse(&format!("{:x}-{:x} r-xp 00000000 fd:00 1 /data/app/x/lib/arm64/libminecraftpe.so\n", BASE, BASE + 0x10000)) }
fn table(id: &'static str) -> [GameTable; 1] { [GameTable { version: "test", game_id: id, fns: &[] }] }

#[test] fn detect_supported() {
    let elf = eclipse_elf::test_support::synth_elf(Some(&[0xab, 0xcd]), &[1; 64]);
    let read = |a: usize, n: usize| elf.get(a - BASE..a - BASE + n).map(|s| s.to_vec());
    assert!(matches!(detect(&maps(), &table("build-id:abcd"), &read), Detection::Supported { version: "test", base: BASE }));
}
#[test] fn detect_unsupported_reports_id() {
    let elf = eclipse_elf::test_support::synth_elf(Some(&[0x01]), &[1; 64]);
    let read = |a: usize, n: usize| elf.get(a - BASE..a - BASE + n).map(|s| s.to_vec());
    match detect(&maps(), &table("build-id:abcd"), &read) {
        Detection::Unsupported { game_id } => assert_eq!(game_id, "build-id:01"), _ => panic!() }
}
#[test] fn detect_without_build_id_uses_text_hash() {
    let elf = eclipse_elf::test_support::synth_elf(None, &[1; 64]);
    let read = |a: usize, n: usize| elf.get(a - BASE..a - BASE + n).map(|s| s.to_vec());
    match detect(&maps(), &table("build-id:abcd"), &read) {
        Detection::Unsupported { game_id } => assert!(game_id.starts_with("text-sha256:")), _ => panic!() }
}
#[test] fn detect_not_loaded() {
    assert!(matches!(detect(&Maps::parse(""), &table("build-id:ab"), &|_, _| None), Detection::NotLoaded));
}
#[test] fn generated_table_is_present() {
    assert_eq!(v1_21_111::VERSION, "1.21.111");
    assert_eq!(v1_21_111::fns::LocalPlayer_normalTick_RVA, 0x6BEDA24);
    assert!(TABLES.iter().any(|t| t.version == "1.21.111"));
}
#[test] fn field_read_null_object_is_none() {
    assert_eq!(v1_21_111::fields::Actor_position.read(0), None);
}
```

- [ ] **Step 4: Run** `cargo test -p eclipse-sdk` → FAIL.
- [ ] **Step 5: Implementar** `build.rs`, `types.rs`, `field.rs`, `detect.rs`, `lib.rs`.
- [ ] **Step 6: Run** `cargo test -p eclipse-sdk` → PASS. Además: cambiar a mano un arg de `LocalPlayer_normalTick` a `i32` sin `narrow_ok` → `cargo build -p eclipse-sdk` debe fallar con el mensaje de `NarrowArg`; deshacer el cambio.
- [ ] **Step 7: Commit** `git commit -m "feat(sdk): tabla 1.21.111 generada y guardia de versión del juego"`

---

### Task 9: `eclipse-hook` — slots, `guarded` y `define_hook!`

**Files:**
- Create: `crates/eclipse-hook/Cargo.toml`, `src/lib.rs`, `src/slot.rs`, `src/guard.rs`, `src/macros.rs`
- Test: `crates/eclipse-hook/tests/guard.rs`, `crates/eclipse-hook/tests/ui.rs`, `crates/eclipse-hook/tests/ui/wrong_signature.rs` (+ `.stderr` que genera trybuild)

**Interfaces:**
- Produces:
  - `pub struct HookSlot` con `pub const fn new(name: &'static str) -> Self`, `pub fn name(&self) -> &'static str`, `pub fn original(&self) -> usize`, `pub fn set_original(&self, f: usize)`, `pub fn is_enabled(&self) -> bool`, `pub fn enable(&self)`, `pub fn disable(&self)`, `pub fn stats(&self) -> SlotStats`. Internamente atómicos: `enabled: AtomicBool` (empieza `true`), `original: AtomicUsize`, `calls: AtomicU64`, `panics: AtomicU32`.
  - `pub struct SlotStats { pub calls: u64, pub panics: u32, pub enabled: bool }`
  - `pub fn set_panic_switch(on: bool)`, `pub fn panic_switch() -> bool` (el "panic" global de v78: si está activo, todos los hooks pasan directo).
  - `pub struct PanicReport { pub hook: &'static str, pub message: String, pub location: String }`
  - `pub fn install_panic_hook()` — `std::panic::set_hook` que guarda mensaje y ubicación en un thread-local y hace `log::error!`.
  - `pub fn take_reports() -> Vec<PanicReport>` (cola de máximo 32; se usa `try_lock`, nunca se bloquea dentro del camino de pánico; si la cola está llena se descarta el más viejo).
  - `pub fn guarded<R>(slot: &HookSlot, body: impl FnOnce() -> R, passthrough: impl FnOnce() -> R) -> R` — si `panic_switch()` o `!slot.is_enabled()` → `passthrough()`; si no, cuenta la llamada y corre `body` en `catch_unwind(AssertUnwindSafe(..))`; si hay pánico: `slot.disable()`, `panics += 1`, guarda `PanicReport`, y devuelve `passthrough()`.
  - `pub fn catch<R>(default: R, f: impl FnOnce() -> R) -> R` — para exports JNI: `catch_unwind`, si hay pánico devuelve `default`.
  - Macro (forma exacta):

```rust
eclipse_hook::define_hook! {
    pub static NORMAL_TICK: HookSlot = "LocalPlayer_normalTick";
    pub unsafe extern "C" fn normal_tick_detour(this: *mut LocalPlayer) -> ()
        as eclipse_sdk::v1_21_111::fns::LocalPlayer_normalTick
    |original| {
        // cuerpo; `original` es la función original con el tipo generado
    }
}
```
  Genera: el `static` `HookSlot`; la función detour; dentro, `let original: $FnType = transmute(SLOT.original());` y `guarded(&SLOT, || cuerpo, || original(args...))`; y **`const _: $FnType = normal_tick_detour;`**, que hace que una firma distinta a la de la tabla no compile (C1 del spec). `original()` nunca es 0 cuando el detour corre: la Tarea 10 hace que Dobby escriba el trampolín directamente en el atómico del slot antes de activar el parche.

- [ ] **Step 1: Write the failing tests** (`tests/guard.rs`, sin juego: la "original" es una función normal):

```rust
use eclipse_hook::*;
type AddFn = unsafe extern "C" fn(a: u64, b: u64) -> u64;
unsafe extern "C" fn real_add(a: u64, b: u64) -> u64 { a + b }

define_hook! {
    static ADD: HookSlot = "test_add";
    unsafe extern "C" fn add_detour(a: u64, b: u64) -> u64 as AddFn
    |original| { if a == 13 { panic!("trece") } original(a, b) * 10 }
}
fn reset() { ADD.set_original(real_add as usize); ADD.enable(); set_panic_switch(false); }

#[test] fn body_runs_normally() { reset(); assert_eq!(unsafe { add_detour(2, 3) }, 50); }
#[test] fn panic_falls_back_to_original_and_disables() {
    reset();
    assert_eq!(unsafe { add_detour(13, 1) }, 14);
    assert!(!ADD.is_enabled());
    assert!(take_reports().iter().any(|r| r.hook == "test_add" && r.message.contains("trece")));
}
#[test] fn after_panic_calls_go_straight_to_original() {
    reset(); unsafe { add_detour(13, 1) };
    let before = ADD.stats();
    for _ in 0..1000 { assert_eq!(unsafe { add_detour(13, 1) }, 14); }
    assert_eq!(ADD.stats().panics, before.panics);
}
#[test] fn panic_switch_bypasses_body() {
    reset(); set_panic_switch(true);
    assert_eq!(unsafe { add_detour(2, 3) }, 5);
    set_panic_switch(false);
}
#[test] fn catch_returns_default_on_panic() { assert_eq!(catch(7, || -> i32 { panic!("x") }), 7); }
```
  Los tests comparten estado global: marcar el archivo para que corra en un solo hilo (`#[serial]` de `serial_test`, o un `Mutex` estático que cada test toma).

  `tests/ui/wrong_signature.rs`: el mismo `define_hook!` con `a: u32` en el detour contra `AddFn` → debe **no compilar**. `tests/ui.rs`: `trybuild::TestCases::new().compile_fail("tests/ui/*.rs");`

- [ ] **Step 2: Run** `cargo test -p eclipse-hook` → FAIL.
- [ ] **Step 3: Implementar** `slot.rs`, `guard.rs`, `macros.rs`.
- [ ] **Step 4: Run** `cargo test -p eclipse-hook` → PASS (incluido el compile-fail).
- [ ] **Step 5: Commit** `git commit -m "feat(hook): hooks tipados con catch_unwind y desactivación ante pánico"`

---

### Task 10: `eclipse-hook` — instalación con Dobby

**Files:**
- Create: `third_party/dobby/arm64-v8a/libdobby.a` (copiado de `legacy/Apollon_Client_ImGui/app/src/main/jni/libraries/arm64-v8a/libdobby.a`), `third_party/dobby/README.md` (origen y por qué)
- Create: `crates/eclipse-hook/build.rs`, `crates/eclipse-hook/src/install.rs`
- Test: `crates/eclipse-hook/tests/install.rs`

**Interfaces:**
- Consumes: `HookSlot` (Tarea 9), `eclipse_mem::Maps`.
- Produces:
  - `pub enum HookError { Unsupported, NotExecutable(usize), SymbolNotFound(&'static str), Dobby(i32) }` con `Display` en español.
  - `pub fn check_target(maps: &Maps, addr: usize) -> Result<(), HookError>` — la dirección cae en una región con `exec`.
  - `pub unsafe fn install(slot: &'static HookSlot, target: usize, detour: usize) -> Result<(), HookError>` — `check_target` con `Maps::current()`, después `DobbyHook(target, detour, slot.original_ptr())`, donde `original_ptr()` (añadir a `HookSlot`, `pub(crate)`) es `AtomicUsize::as_ptr() as *mut *mut c_void`: Dobby rellena el trampolín antes de activar el parche, así que el detour nunca ve un 0. Si Dobby devuelve distinto de 0 → `Err(Dobby(código))` y el slot queda deshabilitado. En targets que no son android → `Err(Unsupported)`.
  - `pub unsafe fn install_symbol(slot: &'static HookSlot, symbol: &'static CStr, detour: usize) -> Result<(), HookError>` — `dlsym(RTLD_DEFAULT, symbol)`; nulo → `SymbolNotFound`.
  - `pub struct HookSpec { pub slot: &'static HookSlot, pub rva: usize, pub detour: usize }`
  - `pub fn install_all(base: usize, specs: &[HookSpec]) -> Vec<(&'static str, Result<(), HookError>)>` — intenta todos aunque alguno falle; registra cada resultado con `log`.
- `build.rs`: solo si `CARGO_CFG_TARGET_OS == "android"`: `cargo:rustc-link-search=native=<repo>/third_party/dobby/arm64-v8a`, `cargo:rustc-link-lib=static=dobby`, `cargo:rustc-link-lib=c++_static`, `cargo:rustc-link-lib=c++abi`.

- [ ] **Step 1: Write the failing tests**

```rust
use eclipse_hook::*; use eclipse_mem::Maps;
const M: &str = "1000-2000 r-xp 0 0:0 0 /x/libminecraftpe.so\n2000-3000 rw-p 0 0:0 0 /x/libminecraftpe.so\n";
#[test] fn target_in_exec_region_is_ok() { assert!(check_target(&Maps::parse(M), 0x1800).is_ok()); }
#[test] fn target_in_data_region_is_rejected() {
    assert!(matches!(check_target(&Maps::parse(M), 0x2800), Err(HookError::NotExecutable(0x2800))));
}
#[test] fn target_outside_any_region_is_rejected() { assert!(check_target(&Maps::parse(M), 0x9000).is_err()); }
#[cfg(not(target_os = "android"))]
#[test] fn host_install_is_unsupported() {
    static S: HookSlot = HookSlot::new("x");
    assert!(matches!(unsafe { install(&S, 0x1800, 0x1900) }, Err(HookError::Unsupported)));
}
```

- [ ] **Step 2: Run** `cargo test -p eclipse-hook --test install` → FAIL.
- [ ] **Step 3: Implementar** `install.rs` y `build.rs`; copiar `libdobby.a` y escribir `third_party/dobby/README.md`.
- [ ] **Step 4: Run** `cargo test -p eclipse-hook` → PASS, y `cargo ndk -t arm64-v8a -P 28 build -p eclipse-hook --release` enlaza sin símbolos faltantes.
- [ ] **Step 5: Commit** `git commit -m "feat(hook): instalación con Dobby y validación de destino ejecutable"`

---

### Task 11: Exportador de crashdumps

**Files:**
- Create: `crates/eclipse-android/src/crashdump.rs`
- Test: tests unitarios en el mismo archivo (`#[cfg(test)] mod tests`)
- Create: `docs/guias/depurar-crash.md`

**Interfaces:**
- Consumes: `install_symbol`, `HookSlot` (Tarea 10).
- Produces:
  - `pub fn extract_dump_path(formatted: &[u8]) -> Option<&[u8]>` — busca `b"dump path:"`, salta espacios, toma hasta fin/espacio/`\n`/`\0`; válido solo si termina en `.dmp`, empieza por `/` y no contiene `'`.
  - `pub fn write_export_command(src: &[u8], dst_dir: &[u8], out: &mut [u8]) -> Option<usize>` — escribe en `out` `cp -f '<src>' '<dst_dir>/' && chmod 0664 '<dst_dir>/<archivo>'` y devuelve la longitud; `None` si no cabe. **Sin asignar memoria.**
  - `pub fn init()` — engancha `__android_log_vprint` y `__android_log_write` con `install_symbol`; crea el directorio destino; copia los `.dmp` que ya existan en el origen (aquí sí se puede asignar memoria: no es contexto de señal).
- **Contexto de señal:** los detours se ejecutan dentro del callback de Breakpad. No pueden asignar memoria, tomar locks, usar `log` ni `format!`. Por eso **no usan `guarded`/`define_hook!`**: son `unsafe extern "C" fn` escritas a mano que trabajan con un buffer de pila `[u8; 1024]`, y solo actúan si el formato (o el texto, en `write`) contiene `b"dump path"`.
- **`va_list` en aarch64** (no hay `VaList` estable en Rust): el detour de `__android_log_vprint(prio: c_int, tag: *const c_char, fmt: *const c_char, ap: *mut [u64; 4])` recibe el `va_list` por puntero (AAPCS64: struct de 32 bytes que se pasa por referencia). Para formatear sin consumirlo: `let mut copy = *ap;` (en aarch64 copiar los 32 bytes es exactamente `va_copy`) y llamar a `vsnprintf(buf, len, fmt, &mut copy as *mut _ as *mut c_void)` declarado con `extern "C"`. Después se llama a la original con el `ap` intacto.
- Lanzar la copia: `fork()`; en el hijo `execl("/system/bin/sh", "sh", "-c", cmd, NULL)` y `_exit(127)` si falla; el padre no espera (como v78).

- [ ] **Step 1: Write the failing tests**

```rust
#[test] fn extract_dump_path_basic() {
    assert_eq!(extract_dump_path(b"Breakpad _dumpCallback called, dump path: /data/user/0/com.mojang.minecraftpe/crash/ab-12.dmp"),
               Some(&b"/data/user/0/com.mojang.minecraftpe/crash/ab-12.dmp"[..]));
}
#[test] fn extract_dump_path_trailing_whitespace() {
    assert_eq!(extract_dump_path(b"dump path: /a/b.dmp\n\0"), Some(&b"/a/b.dmp"[..]));
}
#[test] fn extract_dump_path_rejects() {
    assert_eq!(extract_dump_path(b"dump path: %s"), None);
    assert_eq!(extract_dump_path(b"dump path: /a/b.txt"), None);
    assert_eq!(extract_dump_path(b"dump path: /a/x'y.dmp"), None);
    assert_eq!(extract_dump_path(b"otra cosa"), None);
}
#[test] fn export_command_exact() {
    let mut out = [0u8; 256];
    let n = write_export_command(b"/s/c/a.dmp", b"/d", &mut out).unwrap();
    assert_eq!(&out[..n], b"cp -f '/s/c/a.dmp' '/d/' && chmod 0664 '/d/a.dmp'");
}
#[test] fn export_command_too_small() { assert_eq!(write_export_command(b"/s/a.dmp", b"/d", &mut [0u8; 8]), None); }
```

- [ ] **Step 2: Run** `cargo test -p eclipse-android crashdump` → FAIL.
- [ ] **Step 3: Implementar** `crashdump.rs`.
- [ ] **Step 4: Run** `cargo test -p eclipse-android crashdump` → PASS.
- [ ] **Step 5: Escribir `docs/guias/depurar-crash.md`**: la receta del §5 de `legacy/docs/FIX_CRASH_SHULKER_useItemOn.md` actualizada: logcat con `-b main,system,crash,events`, `adb pull` del destino, simbolizar con los símbolos de `target/symbols/<build-id>/` (ya no hace falta recompilar sin strip), `legacy/tools/parse_minidump.py` hasta que exista `eclipse-tools symbolize` (fase 7), y `addr2line -e target/symbols/<id>/libReverseSigma.so <offset>` desde el NDK.
- [ ] **Step 6: Commit** `git commit -m "feat(android): exportador de minidumps de Breakpad sin asignar memoria en el handler"`

---

### Task 12: Arranque, exports JNI y primer hook real

**Files:**
- Create: `java/com/mojang/minecraftpe/platforms/{Bootstrap,Platform1,Platform2}.java` (copiados de `legacy/Apollon_Client_ImGui/app/src/main/java/...` sin cambios)
- Modify: `crates/eclipse-android/Cargo.toml` (deps + features `chaos`, `crash-test`, `force-unsupported` → reenvía a `eclipse-sdk/force-unsupported`)
- Create: `crates/eclipse-android/src/{boot.rs,jni_exports.rs,status.rs,ticks.rs}`; Modify: `src/lib.rs`
- Create: `xtask/src/exports.rs`; Modify: `xtask/src/main.rs`
- Modify: `docs/porting-status.md`, `docs/testing/device-checklist.md`

**Interfaces:**
- Consumes: todo lo anterior.
- Produces:
  - `pub fn wait_for_module(find: &dyn Fn() -> Option<usize>, timeout: Duration, poll: Duration) -> Result<usize, WaitTimeout>` (con `std::thread::sleep(poll)` entre intentos).
  - `pub enum BootStatus { Waiting, Timeout, Unsupported { game_id: String }, Running { version: &'static str, hooks_ok: usize, hooks_failed: usize } }`; `pub fn status() -> BootStatus` (clonado de un `RwLock`).
  - `pub fn window_rect_string(rect: Option<(i32, i32, i32, i32)>) -> String` → `"x|y|w|h"`, `None` → `"0|0|0|0"`.
  - `#[no_mangle] pub extern "system" fn JNI_OnLoad(vm: *mut jni::sys::JavaVM, _: *mut c_void) -> jint` → lanza el hilo `eclipse-boot` y devuelve `JNI_VERSION_1_6`; todo dentro de `eclipse_hook::catch`.
  - Exports `Java_com_mojang_minecraftpe_platforms_Platform2_<nombre>` para los 11 `native` de `Platform2.java` (`init`, `resize`, `step`, `imgui_1Shutdown`, `MotionEventClick`, `getWindowRect`, `getExtraRects`, `pollTextRequest`, `submitText`, `getBlurRadius`, `setBlurSupported`), cada uno envuelto en `eclipse_hook::catch`. En esta fase: `step` hace `glClearColor(0,0,0,0)` + `glClear(GL_COLOR_BUFFER_BIT)` (enlazar `GLESv3`); `getWindowRect` → `window_rect_string(None)`; `getExtraRects` → `""`; `pollTextRequest` → `null`; `getBlurRadius` → `0`; el resto no hace nada.
  - `cargo xtask check-exports` — lee los `native` de `java/.../Platform2.java`, construye el nombre JNI (`_` → `_1`), y comprueba con `object` que todos están en los símbolos dinámicos de `dist/arm64-v8a/libReverseSigma.so`; lista los que falten y sale con 1.
- Secuencia del hilo `eclipse-boot`: `android_logger` (tag `Eclipse`) → `install_panic_hook()` → `crashdump::init()` → `wait_for_module(|| Maps::current().ok()?.module_base("libminecraftpe.so"), 60 s, 100 ms)` → `detect(&maps, TABLES, &|a, n| eclipse_mem::read_bytes(a, n))` → si `Supported`: `set_game`, `install_all(base, &[HookSpec { slot: &NORMAL_TICK, rva: fns::LocalPlayer_normalTick_RVA, detour: normal_tick_detour as usize }])` y `Running`; si `Unsupported`: log `"versión del juego no soportada: <id>"`, ningún hook.
- `ticks.rs`: `define_hook!` de `LocalPlayer_normalTick`; el cuerpo suma a un `AtomicU64` y cada 200 ticks hace `log::info!("tick {n}")`. Con la feature `chaos`: el cuerpo hace `panic!("chaos")` cada 50 ticks, y el hilo de arranque vuelve a habilitar el slot cada 5 s para que el pánico se repita.

- [ ] **Step 1: Write the failing tests** (en `boot.rs` / `jni_exports.rs` y `xtask/src/exports.rs`):

```rust
#[test] fn wait_for_module_finds_after_retries() {
    let n = std::cell::Cell::new(0);
    let r = wait_for_module(&|| { n.set(n.get() + 1); (n.get() >= 3).then_some(0x7000) },
                            Duration::from_secs(1), Duration::from_millis(1));
    assert_eq!(r, Ok(0x7000)); assert_eq!(n.get(), 3);
}
#[test] fn wait_for_module_times_out() {
    assert!(wait_for_module(&|| None, Duration::from_millis(20), Duration::from_millis(5)).is_err());
}
#[test] fn window_rect_default_before_init() {
    assert_eq!(window_rect_string(None), "0|0|0|0");
    assert_eq!(window_rect_string(Some((1, 2, 30, 40))), "1|2|30|40");
}
// xtask
#[test] fn jni_name_mangling() {
    assert_eq!(jni_symbol("com.mojang.minecraftpe.platforms.Platform2", "imgui_Shutdown"),
               "Java_com_mojang_minecraftpe_platforms_Platform2_imgui_1Shutdown");
}
#[test] fn parses_natives_from_java() {
    let src = std::fs::read_to_string("../java/com/mojang/minecraftpe/platforms/Platform2.java").unwrap();
    assert_eq!(native_methods(&src).len(), 11);
}
```

- [ ] **Step 2: Run** `cargo test -p eclipse-android -p xtask` → FAIL.
- [ ] **Step 3: Implementar** `boot.rs`, `jni_exports.rs`, `status.rs`, `ticks.rs`, `exports.rs`, y copiar los `.java`.
- [ ] **Step 4: Run** `cargo test --workspace` → PASS.
- [ ] **Step 5: Comprobar exports**

Run: `cargo xtask build && cargo xtask check-exports`
Expected: `11/11 exports presentes`.

- [ ] **Step 6: Prueba en dispositivo — versión soportada.** Copiar `dist/arm64-v8a/libReverseSigma.so` a `legacy/build/arm64-v8a/`, dejar `Minecraft 1.21.111.apk` en `legacy/`, correr `legacy/tools/build_mc_apk.sh`, instalar el APK resultante y luego:

```bash
adb logcat -G 16M && adb logcat -c
adb logcat -v time -s Eclipse
```
Expected, en este orden: la estrategia de lectura elegida, `juego detectado: 1.21.111`, `hook LocalPlayer_normalTick instalado`, y al entrar a un mundo `tick 200`, `tick 400`… El menú de v78 no aparece (todavía no hay UI); el juego se puede jugar con normalidad.

- [ ] **Step 7: Prueba en dispositivo — robustez.** `cargo xtask build --features chaos`, reconstruir el APK, jugar 5 minutos en un mundo.
Expected: el juego no se cierra; el log muestra un `PanicReport` de `LocalPlayer_normalTick` aproximadamente cada 5 s.

- [ ] **Step 8: Prueba en dispositivo — versión no soportada.** `cargo xtask build --features force-unsupported`, reconstruir e instalar.
Expected: `versión del juego no soportada: build-id:…`, ninguna línea `hook … instalado`, el juego funciona normal.

- [ ] **Step 9: Prueba en dispositivo — crashdump.** `cargo xtask build --features crash-test` (feature solo de prueba en `eclipse-android`: el décimo `step()` escribe en la dirección 0 con `write_volatile`, un SIGSEGV de verdad como los de v78), reconstruir e instalar, abrir el juego.
Expected: el juego se cierra; en logcat aparece `Breakpad _dumpCallback called, dump path: …dmp`; `adb shell ls -l /sdcard/Android/data/com.mojang.minecraftpe/files/games/com.mojang/crashdumps` muestra el `.dmp` con `-rw-rw-r--`; `adb pull` funciona. Volver a instalar el build normal.
- [ ] **Step 10: Actualizar docs**: en `docs/porting-status.md` marcar "Arranque / JNI / crashdump / guardia de versión" como **verificado**; en `docs/testing/device-checklist.md` copiar los Steps 6–9 como filas de la sección "Cimientos".
- [ ] **Step 11: Commit**

```bash
git add java crates/eclipse-android xtask docs
git commit -m "feat(android): arranque, exports JNI de Platform2 y primer hook real con prueba de caos"
```

---

## Al terminar este plan

Escribir el plan de la **fase 3 (núcleo + UI)** con superpowers:writing-plans,
partiendo de la hoja de ruta (`2026-12-13-eclipse-rust-roadmap.md`), el spec
§6.5–6.7 y el código de estas tareas.
