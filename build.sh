#!/usr/bin/env bash
# ============================================================
#  GymStore Manager — Linux/macOS Build Script
# ============================================================

set -euo pipefail

BINARY="GymStoreManager"
SRC="main.cpp"
FLAGS="-std=c++17 -O2 -Wall -Wextra"

echo "[1/3] Checking for compiler..."

if command -v g++ &>/dev/null; then
    CXX="g++"
elif command -v clang++ &>/dev/null; then
    CXX="clang++"
else
    echo "[ERROR] No C++ compiler found. Install g++ or clang++."
    exit 1
fi

echo "  Found: $CXX"
echo "[2/3] Compiling..."
$CXX $FLAGS -o "$BINARY" "$SRC"
echo "[3/3] Build successful!  ->  ./$BINARY"
echo ""
echo "Run:  ./$BINARY"
