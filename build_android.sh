#!/usr/bin/env bash
# Compila la libreria para arm64 (Android). NO VERIFICADO en este entorno:
# requiere Rust con el target aarch64-linux-android, cargo-ndk y el NDK.
set -euo pipefail
rustup target add aarch64-linux-android
cargo install cargo-ndk --locked
cargo ndk -t arm64-v8a -o ./jniLibs build --release
