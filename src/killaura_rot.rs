//! Modos de rotacion de KillauraR (killaurar_eclipse.h).
//!
//! El orden de los valores es el de las configuraciones guardadas: no
//! reordenar. Los modos nuevos se agregan siempre al final, antes de COUNT,
//! y su nombre en ROT_NAMES en el mismo orden.

use crate::im_clamp;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
#[repr(usize)]
pub enum RotMode {
    None = 0,
    Smooth,
    Nemesis,
    Strafe,
    Vortex,
    FrontStrafe,
    AirHvhPro,
    Atomic,
    Alpha,
    Score,
    Legion,
    Valhalla,
    Berserk,
    Ragnarok,
    Fenrir,
    Eclipse,
    FrontsX,
    Hc,
    Fear,
    TestRot,
}

pub const ROT_COUNT: usize = 20;

/// Mismos textos que kGaxRotNames del C++.
pub const ROT_NAMES: [&str; ROT_COUNT] = [
    "None", "Smooth", "Nemesis", "Strafe", "Vortex", "FrontStrafe", "AirHvH Pro", "Atomic", "Alpha",
    "Score", "Legion", "Valhalla", "Berserk", "Ragnarok", "Fenrir", "Eclipse", "FrontsX", "HC",
    "Fear", "TestRot",
];

const ALL: [RotMode; ROT_COUNT] = [
    RotMode::None,
    RotMode::Smooth,
    RotMode::Nemesis,
    RotMode::Strafe,
    RotMode::Vortex,
    RotMode::FrontStrafe,
    RotMode::AirHvhPro,
    RotMode::Atomic,
    RotMode::Alpha,
    RotMode::Score,
    RotMode::Legion,
    RotMode::Valhalla,
    RotMode::Berserk,
    RotMode::Ragnarok,
    RotMode::Fenrir,
    RotMode::Eclipse,
    RotMode::FrontsX,
    RotMode::Hc,
    RotMode::Fear,
    RotMode::TestRot,
];

impl RotMode {
    /// Igual que ImClamp(valor, 0, COUNT - 1) en el C++.
    pub fn from_index(i: i32) -> RotMode {
        let max = (ROT_COUNT - 1) as i32;
        ALL[im_clamp(i, 0, max) as usize]
    }

    pub fn name(self) -> &'static str {
        ROT_NAMES[self as usize]
    }

    /// Solo si hay objetivo, y no en None ni en Strafe (que no gira la cabeza).
    pub fn applies_rotation(self, has_targets: bool) -> bool {
        has_targets && self != RotMode::None && self != RotMode::Strafe
    }

    /// Modos que aplican el contrapeso de orbita (Vortex, FrontStrafe, Alpha).
    pub fn orbit_counterweight(self) -> bool {
        matches!(self, RotMode::Vortex | RotMode::FrontStrafe | RotMode::Alpha)
    }
}

/// Oscilacion de Strafe (sway temporal). `clock_seconds` es el reloj
/// monotonico desde el arranque. Devuelve (delta pitch, delta yaw).
pub fn strafe_sway(clock_seconds: f64) -> (f32, f32) {
    let t = (clock_seconds * 1000.0) as f32 * 0.1;
    (t.sin() * 10.0, t.cos() * 10.0)
}

/// Guarda la ultima rotacion valida. Si un modo deja un valor no finito,
/// se devuelve la ultima valida (v40 del C++).
#[derive(Clone, Copy, Debug, Default)]
pub struct RotState {
    last_rot: (f32, f32),
    last_head: f32,
}

impl RotState {
    pub fn commit(&mut self, rot: (f32, f32), head_yaw: f32) -> ((f32, f32), f32) {
        if rot.0.is_finite() && rot.1.is_finite() && head_yaw.is_finite() {
            self.last_rot = rot;
            self.last_head = head_yaw;
            (rot, head_yaw)
        } else {
            (self.last_rot, self.last_head)
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn names_match_count_and_order() {
        assert_eq!(ROT_NAMES.len(), ROT_COUNT);
        assert_eq!(ALL.len(), ROT_COUNT);
        assert_eq!(RotMode::None.name(), "None");
        assert_eq!(RotMode::TestRot.name(), "TestRot");
        assert_eq!(RotMode::AirHvhPro.name(), "AirHvH Pro");
    }

    #[test]
    fn from_index_clamps() {
        assert_eq!(RotMode::from_index(-5), RotMode::None);
        assert_eq!(RotMode::from_index(99), RotMode::TestRot);
        assert_eq!(RotMode::from_index(4), RotMode::Vortex);
    }

    #[test]
    fn strafe_and_none_do_not_rotate() {
        assert!(!RotMode::None.applies_rotation(true));
        assert!(!RotMode::Strafe.applies_rotation(true));
        assert!(RotMode::Smooth.applies_rotation(true));
        assert!(!RotMode::Smooth.applies_rotation(false));
    }

    #[test]
    fn non_finite_falls_back_to_last_valid() {
        let mut st = RotState::default();
        assert_eq!(st.commit((10.0, 20.0), 30.0), ((10.0, 20.0), 30.0));
        assert_eq!(st.commit((f32::NAN, 1.0), 2.0), ((10.0, 20.0), 30.0));
    }
}
