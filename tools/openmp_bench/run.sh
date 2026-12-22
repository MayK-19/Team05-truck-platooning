#!/usr/bin/env bash
# OpenMP measurements for issue #26. Linux or WSL, needs git, gcc and python3.
#   bash tools/openmp_bench/run.sh [output folder]
# Takes the code from the tag baseline-sprint1 and changes nothing in src/.
set -euo pipefail

here="$(cd "$(dirname "$0")" && pwd)"
repo="$(git -C "$here" rev-parse --show-toplevel)"
out="${1:-$repo/openmp-results}"
build="$(mktemp -d)"
trap 'rm -rf "$build"' EXIT
mkdir -p "$out"

for f in platoon.h platoon_openmp.c; do
    git -C "$repo" show "baseline-sprint1:src/$f" > "$build/$f"
done
gcc -Wall -O2 -fopenmp "$build/platoon_openmp.c" -o "$build/baseline"
gcc -Wall -Wextra -O2 -fopenmp -I"$build" "$here/bench.c" -o "$build/bench"
gcc -Wall -Wextra -Wno-unknown-pragmas -O2 -I"$build" "$here/bench.c" -o "$build/bench_seq"

{
    date -u +"date: %Y-%m-%d %H:%M UTC"
    echo "kernel: $(uname -sr)"
    gcc --version | head -1
    lscpu | grep -E '^(Model name|CPU\(s\)|Thread|Core|Socket|L1d|L2|L3|Hypervisor)' || true
} > "$out/machine.txt"

echo "1/3 same result for every thread count"
"$build/bench" verify 100000 1000 | tee "$out/verify.txt"

echo "2/3 unchanged baseline program, 10 runs"
for _ in $(seq 10); do "$build/baseline"; done > "$out/baseline.txt"

echo "3/3 different platoon sizes, 10 runs each"
csv="$out/timings.csv"
echo "trucks,steps,repeat,threads,total_s,loop_s,smallest_gap_m,average_speed_mps" > "$csv"
while read -r trucks steps; do
    "$build/bench_seq" time "$trucks" "$steps" 10 >> "$csv"
    "$build/bench"     time "$trucks" "$steps" 10 >> "$csv"
done <<'SIZES'
5 10000
1000 10000
10000 2000
100000 1000
1000000 100
SIZES

python3 "$here/summary.py" "$out" | tee "$out/summary.md"
