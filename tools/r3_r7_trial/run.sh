#!/bin/bash
# Trial run of the R3 to R7 test cases on the DDS prototype (issue #30).
# Needs: gcc, make and cyclonedds-dev (Ubuntu). Takes about 25 seconds.
# Usage: tools/r3_r7_trial/run.sh [commit]      (default: a1b2e25)
# The prototype is read from the git history. Everything is built in a temporary folder.
set -eu
cd "$(dirname "$0")"
here=$PWD
commit=${1:-a1b2e25}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

(cd "$(git rev-parse --show-toplevel)" && git archive "$commit" src) | tar x -C "$work"
make -s -C "$work/src" platoon_dds
gcc -Wall -Wextra -O2 -I"$work/src" "$here/trial_model.c" -lm -o "$work/trial_model"
gcc -Wall -Wextra -O2 -I"$work/src/build" "$here/trial_dds.c" "$work/src/build/platoon_msgs.c" \
    -lddsc -lm -o "$work/trial_dds"

echo "prototype $(git rev-parse --short "$commit"), $(gcc -dumpfullversion), $(uname -sr)"
"$work/trial_model" || true

# Each run gets its own DDS domain, so the runs cannot hear each other.
dds_run() {   # <mode> <domain>
    export CYCLONEDDS_URI="<CycloneDDS><Domain id=\"$2\"/></CycloneDDS>"
    "$work/src/platoon_dds" 1 > "$work/follower_$1.log" &
    local follower=$!
    "$work/trial_dds" "$1" > "$work/result_$1.log" 2>&1 || true
    kill "$follower" 2>/dev/null || true
    wait "$follower" 2>/dev/null || true
}
dds_run steady 10                      # alone, because it measures time
n=11
for mode in sender repeat older order loss; do dds_run "$mode" $n & n=$((n + 1)); done
wait
for mode in steady sender repeat older order loss; do cat "$work/result_$mode.log"; done
