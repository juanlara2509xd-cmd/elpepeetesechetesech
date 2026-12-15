//! Eclipse: port parcial de la parte C++ a Rust.
//!
//! Estado: solo la logica sin dependencias del juego esta portada
//! (registro de modulos, configuracion, vector y modos de rotacion de
//! KillauraR). Hooks, JNI, ImGui, render y el resto de modulos NO estan
//! portados. Ver README.md.

pub mod config;
pub mod killaura_rot;
pub mod math;

/// Generado por tools/gen_modules.py desde lang_eclipse.h y variables.h.
#[allow(non_upper_case_globals)]
pub mod modules;

pub use modules::{ModuleInfo, DEFAULTS, MODULES, MOD_COUNT};

/// Mismos valores que build_info.h del proyecto C++.
pub const ECLIPSE_VERSION: &str = "1.0.0";
pub const ECLIPSE_BUILD: u32 = 71;
pub const ECLIPSE_BUILD_DATE: &str = "2026-10-26";

/// Paginas del menu, en el mismo orden que EclipsePage de variables.h.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Page {
    Movement,
    Combat,
    Building,
    Players,
    Visuals,
    Hud,
    Appearance,
    Keybinds,
    Other,
    Config,
    Info,
}

pub const PAGE_COUNT: usize = 11;

/// Banderas de ModuleFlags de lang_eclipse.h.
pub mod flags {
    pub const NONE: u32 = 0;
    /// Se oculta cuando hay anti-cheat (isLANGame).
    pub const NOLAN: u32 = 1 << 0;
    /// Al cambiar hay que reconstruir los chunks.
    pub const XRAY: u32 = 1 << 1;
    /// Aparece en la lista de modulos activos del HUD.
    pub const LIST: u32 = 1 << 2;
}

/// Busca un modulo por su clave de config. Devuelve su indice (MOD_*).
pub fn find_module_by_key(key: &str) -> Option<usize> {
    MODULES.iter().position(|m| m.key == key)
}

/// Igual que ImClamp de Dear ImGui.
pub fn im_clamp<T: PartialOrd>(v: T, lo: T, hi: T) -> T {
    if v < lo {
        lo
    } else if v > hi {
        hi
    } else {
        v
    }
}
