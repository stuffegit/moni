#!/usr/bin/env bash

set -e

SRC="src/main.cpp"
OUT="build/moni"

echo "[+] Compiling..."
g++ -std=c++17 -O2 -Wall -Wextra "$SRC" -o "$OUT"

echo "[+] Running..."
echo "----------------------------------------"

./"$OUT"
