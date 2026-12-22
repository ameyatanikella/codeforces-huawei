#!/bin/bash
# Preflight compact files and the independent math tests before comparing.
set -eu
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
for arm in "$@"; do
 echo "$(date -u) starting $arm"
 case "$arm" in
  equator37) bash checkresidual.sh asan >../v37/residual_preflight.log 2>&1 || { tail -12 ../v37/residual_preflight.log |cut -c1-170; continue; };;
  stride37) bash checkwalklaw.sh asan >../v37/walklaw_preflight.log 2>&1 || { tail -12 ../v37/walklaw_preflight.log |cut -c1-170; continue; };;
 esac
 bash proof_next37.sh "$arm" >"../v37/${arm}_proof.log" 2>&1 || { tail -10 "../v37/${arm}_proof.log"|cut -c1-196;continue; }
 tail -1 "../v37/${arm}_proof.log";echo "$(date -u) checked $arm"
done
if [[ "$1" == together37 ]];then
 python3 -u mapexamples37.py >../v37/maps37examples.log 2>&1
fi
