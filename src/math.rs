//! Vectores y constantes de Vector.h. Solo lo que usa la logica portada.

use std::ops::{Add, Div, Mul, Sub};

pub const PI: f32 = 3.1415927;
/// Radianes a grados (igual que DEG_RAD en C++).
pub const DEG_RAD: f32 = 180.0 / PI;
/// Grados a radianes (igual que RAD_DEG en C++).
pub const RAD_DEG: f32 = PI / 180.0;
pub const HITBOX_HEIGHT: f32 = 1.8;
pub const HITBOX_WIDTH_HALF: f32 = 0.3;

pub fn lerp(a: f32, b: f32, t: f32) -> f32 {
    a + t * (b - a)
}

#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Vec2 {
    pub x: f32,
    pub y: f32,
}

impl Vec2 {
    pub const fn new(x: f32, y: f32) -> Self {
        Self { x, y }
    }

    /// Igual que vec2_t::fromAngle: (-sin, cos).
    pub fn from_angle(angle: f32) -> Self {
        Self::new(-angle.sin(), angle.cos())
    }

    pub fn dot(self, o: Vec2) -> f32 {
        self.x * o.x + self.y * o.y
    }

    pub fn squared_len(self) -> f32 {
        self.x * self.x + self.y * self.y
    }

    pub fn magnitude(self) -> f32 {
        self.squared_len().sqrt()
    }
}

impl Add for Vec2 {
    type Output = Vec2;
    fn add(self, o: Vec2) -> Vec2 {
        Vec2::new(self.x + o.x, self.y + o.y)
    }
}

impl Sub for Vec2 {
    type Output = Vec2;
    fn sub(self, o: Vec2) -> Vec2 {
        Vec2::new(self.x - o.x, self.y - o.y)
    }
}

impl Mul<f32> for Vec2 {
    type Output = Vec2;
    fn mul(self, f: f32) -> Vec2 {
        Vec2::new(self.x * f, self.y * f)
    }
}

impl Div<f32> for Vec2 {
    type Output = Vec2;
    fn div(self, f: f32) -> Vec2 {
        Vec2::new(self.x / f, self.y / f)
    }
}

#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Vec3 {
    pub x: f32,
    pub y: f32,
    pub z: f32,
}

impl Vec3 {
    pub const fn new(x: f32, y: f32, z: f32) -> Self {
        Self { x, y, z }
    }

    pub fn dot(self, o: Vec3) -> f32 {
        self.x * o.x + self.y * o.y + self.z * o.z
    }

    pub fn squared_len(self) -> f32 {
        self.dot(self)
    }

    pub fn magnitude(self) -> f32 {
        self.squared_len().sqrt()
    }
}

impl Add for Vec3 {
    type Output = Vec3;
    fn add(self, o: Vec3) -> Vec3 {
        Vec3::new(self.x + o.x, self.y + o.y, self.z + o.z)
    }
}

impl Sub for Vec3 {
    type Output = Vec3;
    fn sub(self, o: Vec3) -> Vec3 {
        Vec3::new(self.x - o.x, self.y - o.y, self.z - o.z)
    }
}

impl Mul<f32> for Vec3 {
    type Output = Vec3;
    fn mul(self, f: f32) -> Vec3 {
        Vec3::new(self.x * f, self.y * f, self.z * f)
    }
}

impl Div<f32> for Vec3 {
    type Output = Vec3;
    fn div(self, f: f32) -> Vec3 {
        Vec3::new(self.x / f, self.y / f, self.z / f)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn close(a: f32, b: f32) -> bool {
        (a - b).abs() < 1e-4
    }

    #[test]
    fn from_angle_zero_points_up_y() {
        let v = Vec2::from_angle(0.0);
        assert!(close(v.x, 0.0));
        assert!(close(v.y, 1.0));
    }

    #[test]
    fn vec3_ops() {
        let a = Vec3::new(1.0, 2.0, 2.0);
        assert!(close(a.magnitude(), 3.0));
        assert!(close(a.dot(Vec3::new(1.0, 0.0, 0.0)), 1.0));
        assert_eq!(a + a, Vec3::new(2.0, 4.0, 4.0));
        assert_eq!((a - a), Vec3::default());
    }

    #[test]
    fn lerp_endpoints() {
        assert!(close(lerp(2.0, 6.0, 0.0), 2.0));
        assert!(close(lerp(2.0, 6.0, 1.0), 6.0));
    }
}
