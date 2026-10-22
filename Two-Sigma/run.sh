#!/usr/bin/env bash
# Usage:
#   ./run.sh a01             run tests for problems/a01_*.cpp (your code)
#   ./run.sh a               run every most-asked problem (a01-a13)
#   ./run.sh                 run everything
#   ./run.sh --ref a11       run the same tests against solutions/ (reference)
set -u
cd "$(dirname "$0")"

SRC=problems
if [[ "${1:-}" == "--ref" ]]; then
    SRC=solutions
    shift
fi
PREFIX="${1:-}"

CXX="${CXX:-g++-15}"
command -v "$CXX" >/dev/null || CXX=g++
FLAGS=(-DHARNESS -std=c++20 -O2 -Wall -Wno-unused-parameter -Wno-unused-variable -Wno-unused-but-set-variable -fsanitize=address,undefined)
[[ "${NOSAN:-0}" == "1" ]] && FLAGS=(-DHARNESS -std=c++20 -O2 -Wall -Wno-unused-parameter -Wno-unused-variable)

mkdir -p build
total=0
bad=0
for t in tests/${PREFIX}*.test.cpp; do
    [[ -e "$t" ]] || { echo "no tests match '$PREFIX'"; exit 1; }
    name=$(basename "$t" .test.cpp)
    total=$((total + 1))
    echo "=== $name ($SRC) ==="
    if ! "$CXX" "${FLAGS[@]}" -I"$SRC" -I. "$t" -o "build/$name" 2> "build/$name.err"; then
        echo "COMPILE ERROR"
        head -30 "build/$name.err"
        bad=$((bad + 1))
        continue
    fi
    if ! "./build/$name"; then
        bad=$((bad + 1))
    fi
done
echo
echo "$((total - bad))/$total problems fully passing"
[[ $bad -eq 0 ]]
