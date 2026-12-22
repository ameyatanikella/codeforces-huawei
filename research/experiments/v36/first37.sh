#!/bin/bash
# Freeze and verify the first structural v37 variant. Call from the project or from here.
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study"
export S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
arm=${1:-match37}
tag=${2:-start37}
seed=${3:-8737051761}
shuffle=${4:-837512}
for test in proof release panel;do
 log="../v37/${arm}_$test.log"
 echo "$arm $test" "$(date -u)"
 case "$test" in
 proof)
   if ! grep -qs 'Validated 5880 meetings' "$log" || [[ $(grep -c 'Validated 5880 meetings' "$log") != 2 ]];then bash check37.sh "$arm" asan >"$log" 2>&1 || { tail -15 "$log"|cut -c1-140; exit 1; };fi;;
 release)
   if ! grep -qs 'Release validation passed' "$log";then bash release37.sh "$arm" >"$log" 2>&1 || { tail -15 "$log"|cut -c1-140; exit 1; };fi;;
 panel)
   if [[ ! -s "$D/../cf_local/runs/$tag/checksums.json" ]];then python3 -u screen37.py "$tag" "$seed" "$shuffle" "$arm" --siblings 1 >"$log" 2>&1 || { tail -15 "$log"|cut -c1-140; exit 1; };fi;;
 esac
 tail -6 "$log"|cut -c1-200
done
date -u
