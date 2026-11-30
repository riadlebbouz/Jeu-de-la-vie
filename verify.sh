#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

make life-console >/dev/null

echo "[CHECK] unit tests"
./life-console --test

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

echo "[CHECK] glider iteration 4"
./life-console samples/glider.txt --max 4 --output "$tmp/glider" >/dev/null
diff -u tests/expected/glider_4.txt "$tmp/glider/iteration_000004.txt"

echo "[CHECK] blinker iteration 1"
./life-console samples/blinker.txt --max 2 --output "$tmp/blinker" >/dev/null
diff -u tests/expected/blinker_1.txt "$tmp/blinker/iteration_000001.txt"

echo "[CHECK] blinker iteration 2"
diff -u tests/expected/blinker_2.txt "$tmp/blinker/iteration_000002.txt"

echo "[CHECK] demo grid"
./life-console samples/demo.txt --max 3 --output "$tmp/demo" >/dev/null
test -s "$tmp/demo/iteration_000003.txt"

if pkg-config --exists sfml-graphics sfml-window sfml-system; then
    echo "[CHECK] GUI build"
    make gui >/dev/null
    test -x ./life-gui
    echo "[PASS] GUI binary built"
else
    echo "[SKIP] GUI build: SFML not installed"
fi

echo "ALL AUTOMATED CHECKS PASSED"
