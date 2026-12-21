#!/bin/bash
set -eu
cd "$(dirname "$0")"/../../..
for arm in v20 v27b v35 v35b; do
  f=research/experiments/research_v20/bench_shadow_holdout/shh_10_N497.in
  d=bin/v35_study
  echo "$arm"
  /usr/bin/time -l "$d/$arm" <"$f" >"$d/$arm.peak.out"
  "$d/score" "$f" "$d/$arm.peak.out"
done
