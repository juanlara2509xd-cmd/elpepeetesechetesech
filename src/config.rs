//! Estado de los interruptores de modulo, con las mismas claves que cfg en C++.
//! La clave guardada es el nombre de la variable (no renombrar).

use crate::modules::{DEFAULTS, MODULES, MOD_COUNT};
use serde_json::{Map, Value};

#[derive(Clone, Debug, PartialEq)]
pub struct ModuleState {
    values: [bool; MOD_COUNT],
}

impl Default for ModuleState {
    fn default() -> Self {
        Self { values: DEFAULTS }
    }
}

impl ModuleState {
    /// Devuelve false si el indice no existe.
    pub fn is_on(&self, id: usize) -> bool {
        self.values.get(id).copied().unwrap_or(false)
    }

    pub fn set(&mut self, id: usize, on: bool) {
        if let Some(v) = self.values.get_mut(id) {
            *v = on;
        }
    }

    pub fn toggle(&mut self, id: usize) {
        if let Some(v) = self.values.get_mut(id) {
            *v = !*v;
        }
    }

    pub fn get_by_key(&self, key: &str) -> Option<bool> {
        crate::find_module_by_key(key).map(|i| self.values[i])
    }

    /// Devuelve false si la clave no existe.
    pub fn set_by_key(&mut self, key: &str, on: bool) -> bool {
        match crate::find_module_by_key(key) {
            Some(i) => {
                self.values[i] = on;
                true
            }
            None => false,
        }
    }

    /// Restablece todos los modulos a sus valores por defecto.
    pub fn reset(&mut self) {
        self.values = DEFAULTS;
    }

    /// Modulos encendidos que aparecen en la lista activa del HUD (flag LIST).
    pub fn active_list(&self) -> Vec<usize> {
        MODULES
            .iter()
            .enumerate()
            .filter(|(i, m)| self.values[*i] && (m.flags & crate::flags::LIST) != 0)
            .map(|(i, _)| i)
            .collect()
    }

    /// Exporta a un objeto JSON con una clave por modulo.
    pub fn to_json(&self) -> Value {
        let mut m = Map::new();
        for (i, info) in MODULES.iter().enumerate() {
            m.insert(info.key.to_string(), Value::Bool(self.values[i]));
        }
        Value::Object(m)
    }

    /// Carga un objeto JSON. Las claves desconocidas y los valores que no son
    /// booleanos se ignoran. Devuelve cuantos modulos se cargaron.
    pub fn apply_json(&mut self, v: &Value) -> usize {
        let Some(obj) = v.as_object() else {
            return 0;
        };
        let mut loaded = 0;
        for (i, info) in MODULES.iter().enumerate() {
            if let Some(b) = obj.get(info.key).and_then(Value::as_bool) {
                self.values[i] = b;
                loaded += 1;
            }
        }
        loaded
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::modules::MOD_killAura;

    #[test]
    fn defaults_match_registry_size() {
        let s = ModuleState::default();
        assert_eq!(s.to_json().as_object().unwrap().len(), MOD_COUNT);
    }

    #[test]
    fn json_roundtrip() {
        let mut a = ModuleState::default();
        a.set(MOD_killAura, true);
        let json = a.to_json();
        let mut b = ModuleState::default();
        b.set(MOD_killAura, false);
        let loaded = b.apply_json(&json);
        assert_eq!(loaded, MOD_COUNT);
        assert_eq!(a, b);
    }

    #[test]
    fn apply_ignores_unknown_and_non_bool() {
        let mut s = ModuleState::default();
        let v = serde_json::json!({"noSuchModule": true, "killAura": "si"});
        assert_eq!(s.apply_json(&v), 0);
        assert_eq!(s.is_on(MOD_killAura), DEFAULTS[MOD_killAura]);
    }

    #[test]
    fn keybind_key_is_stable() {
        // KillauraR se guarda como "gatoAuraX" aunque su nombre visible cambio.
        assert!(crate::find_module_by_key("gatoAuraX").is_some());
        assert_eq!(crate::find_module_by_key("nope"), None);
    }
}
