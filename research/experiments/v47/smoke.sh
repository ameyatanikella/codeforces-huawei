#!/bin/bash
set -euo pipefail
B=bin/v47_study
R=research/results/v47
D=research/experiments/v47
A=research/experiments/research_v20/bench_shadow_holdout
arm=$1
case "$arm" in
*) src=$B/$arm.cpp;exe=$arm;;
esac
test -f "$src" && test -x "$B/$exe"
(
 echo "$arm"
 /usr/bin/time -l "$B/$exe" <"$A/shh_03_N497.in" >"$B/$arm.mem.out"
 "$B/scorer" "$A/shh_03_N497.in" "$B/$arm.mem.out"
) >"$R/$arm.memory" 2>&1
g++ -std=c++23 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer "$src" -o "$B/$arm.san" 2>"$B/$arm.san.err"
(
 for f in "$A"/shh_{03,07,10,13,23,25}_*.in;do
  echo "$f"
  ROUTE_TL=.75 "$B/$arm.san" <"$f" >"$B/$arm.san.out"
  "$B/scorer" "$f" "$B/$arm.san.out"
 done
) >"$R/$arm.sanitizer" 2>&1
grep -iE 'real|valid|maximum resident' "$R/$arm.memory"
grep -iE 'valid|error' "$R/$arm.sanitizer"
