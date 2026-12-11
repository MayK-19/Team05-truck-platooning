#!/bin/bash
# Starts 3 trucks as 3 separate programs and shows what they print.
# Usage: ./run_dds.sh        (after "make")
#
# Tip: you can also start each truck by hand in its own terminal:
#      ./platoon_dds 2     ./platoon_dds 1     ./platoon_dds 0
cd "$(dirname "$0")"

./platoon_dds 2 > truck2.log &
./platoon_dds 1 > truck1.log &
./platoon_dds 0 > truck0.log &
wait

# One list sorted by time
cat truck0.log truck1.log truck2.log | grep '^t=' | sort
echo
grep smallest truck*.log
