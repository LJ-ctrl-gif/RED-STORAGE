#!/data/data/com.termux/files/usr/bin/bash
set -euo pipefail

if ! command -v cmake >/dev/null 2>&1 || ! command -v clang++ >/dev/null 2>&1; then
    echo "[RED//STORAGE] Installing Termux build tools..."
    pkg update -y
    pkg install -y clang cmake make git
fi

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

echo "[RED//STORAGE] Configuring portable core..."
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
echo "[RED//STORAGE] Building..."
cmake --build build --parallel 2
echo "[RED//STORAGE] Running tests..."
ctest --test-dir build --output-on-failure
echo "[RED//STORAGE] Launching dashboard..."
exec ./build/red-storage
