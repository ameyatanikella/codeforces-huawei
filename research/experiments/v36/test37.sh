#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
export WORKERS=${WORKERS:-4}
unset ROUTE_TL ROUTE_RNG
source low_power_check.sh
function task37 {
    local name=$1 status=0
    shift
    echo "$(date -u)" "$name"
    "$@" >"../v37/$name.log" 2>&1 || status=$?
    echo "$name" "$status"
    tail -7 "../v37/$name.log"|cut -c1-180
    source low_power_check.sh
}
task37 training bash train121.sh
task37 work37 bash work37.sh
task37 confirm37 python3 -u matched37.py confirm37 --run
task37 report python3 summary37.py
date -u
