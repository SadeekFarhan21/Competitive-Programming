#!/usr/bin/env bash
# Start a fresh practice round.
#   ./new_round.sh            archive every problems/*.cpp, then reset all of them to blank stubs
#   ./new_round.sh a b10     archive + reset only files starting with these prefixes
# Archived attempts go to attempts/<timestamp>/. CPH-NG testcases are untouched.
set -euo pipefail
cd "$(dirname "$0")"

prefixes=("$@")
[[ ${#prefixes[@]} -eq 0 ]] && prefixes=("")

dest="attempts/$(date +%Y-%m-%d_%H%M%S)"
mkdir -p "$dest"
n=0
for p in "${prefixes[@]}"; do
    for f in stubs/${p}*.cpp; do
        [[ -e "$f" ]] || { echo "no stub matches '$p'"; continue; }
        b=$(basename "$f")
        cp "problems/$b" "$dest/$b"
        cp "$f" "problems/$b"
        n=$((n + 1))
    done
done
echo "reset $n file(s); previous attempts saved in $dest/"
