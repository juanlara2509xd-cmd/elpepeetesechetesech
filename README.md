# Eclipse (port parcial a Rust)

Port de la parte nativa de Eclipse (C++ de `Apollon_Client_ImGui`) a Rust.
La libreria se llama `ReverseSigma`, igual que `libReverseSigma.so` del
proyecto original.

## Estado: port parcial, sin verificar en el juego

El proyecto C++ tiene unas 32.800 lineas propias. Este port cubre solo la
logica que no depende de punteros del juego. Es menos del 2% de esas lineas.

### Portado

| Parte | Origen C++ | Donde | Verificacion |
|---|---|---|---|
| Registro de los 191 modulos (clave, pagina, banderas, nombres y descripciones en es/en) | `lang_eclipse.h` (`ECLIPSE_MODULES`) | `src/modules.rs` | Generado por script; conteo y orden de claves comparados con el fuente |
| Valores por defecto de los 191 modulos | `variables.h`, `Chams.h` | `src/modules.rs` (`DEFAULTS`) | Generado por script; los 191 encontrados |
| Configuracion de modulos (leer/escribir JSON con claves de C++) | `variables.h` (`cfg`) | `src/config.rs` | Pruebas unitarias escritas |
| Paginas, banderas, `ImClamp` | `variables.h`, `lang_eclipse.h` | `src/lib.rs` | Pruebas unitarias escritas |
| Vectores 2D y 3D, `lerp`, constantes | `Vector.h` (parcial) | `src/math.rs` | Pruebas unitarias escritas |
| Modos de rotacion de KillauraR (20 modos, nombres, clamp, aplicar o no, contrapeso de orbita, oscilacion de Strafe, guarda de valores no finitos) | `killaurar_eclipse.h` | `src/killaura_rot.rs` | Pruebas unitarias escritas |

### No portado

Esto sigue en C++ y no tiene equivalente aqui:

- Hooks y enlace con el juego: Dobby, KittyMemory, Substrate, `main.cpp`, offsets (`offsets.h`, `hook_classes.h`, `hook_utils.h`).
- JNI y ciclo de vida de la Activity (`Platform*.java`, `Bootstrap.java`).
- ImGui y todo el menu: `menu.h`, `menu_utils.h`, `clickgui_eclipse.h`, `eclipse_ui.h`, `backgrounds_eclipse.h`, `bgfilter_eclipse.h`, `theme_eclipse.h`, `hotkeys.h`, `screenbuttons_eclipse.h`.
- Los modulos de logica: KillauraR (solo su tabla de modos, no los modos), CrystalAura y la suite de cristales, explosivos y anclas, Fly, BypassFly, Fly2, Testfly, PacketMine, AutoCity, AutoBed, Surround, SelfTrap, AutoTrap, PistonCrystal, FakePlayer, ESP y render de mundo, Nametags, Charms, Chams, Visuals, NoRender, ViewModel, Chat, AutoHotbar, Offhand, PopCounter, Anti-crash (`GetBlock`), CrashDump, NetInject.
- Helpers compartidos: `crystal_common_eclipse.h`, `explosives_eclipse.h`, `CalcMobAngle` de `Vector.h`.
- Las guardas de `Vector.h` de vec3 (`Get2DDist`, `dist`, `lerp` de vec3) no se portaron porque su semantica no se verifico.
- Carga y guardado del archivo `Eclipse.json` (la importacion de `Gatyo.json` tambien). Requiere leer y escribir archivos desde Android.
- Persistencia de los ajustes de ImGui (tema, fondo, idioma, escalas).

## Compilar

Sin verificar en este entorno. Se necesita Rust estable y el NDK de Android:

```
./build_android.sh
```

Para compilar solo el host y correr las pruebas:

```
cargo test
```

Las pruebas no se ejecutaron. El codigo nunca se compilo en el entorno donde
se escribio, porque no habia toolchain de Rust disponible.

## Regenerar el registro

Si cambia `lang_eclipse.h` o `variables.h`, regenerar los modulos:

```
python3 tools/gen_modules.py <ruta>/lang_eclipse.h src/modules.rs
python3 tools/gen_defaults.py <ruta>/variables.h src/modules.rs /tmp/defaults.rs
```

Luego unir `src/modules.rs` con `/tmp/defaults.rs` (el generador de
defaults solo escribe el bloque `DEFAULTS`). Ver la nota de
`gen_defaults.py` sobre `Chams.h`.

## Reglas que se conservan

- Las claves de config son los nombres de las variables de C++. KillauraR sigue guardándose como `gatoAuraX`.
- Los indices de los modos de rotacion no se reordenan. Los modos nuevos van al final.
- El orden del registro es el de C++, para que los indices `MOD_*` coincidan.
