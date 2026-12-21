#!/bin/bash
set -euo pipefail
B=bin/v44_study
R=research/results/v44
D=research/experiments/v44
arm=$1
log=$R/$arm.transitions
bash $D/compile.sh "${arm}_check" "$arm" 2>"$B/$arm.err"
(
 for i in "$B"/dev/p{01,02,03,05,10,12,16,18,23,25}_s00_*.in;do
  echo "$i"
  ROUTE_TL=.48 "$B/${arm}_check" <"$i" >"$B/$arm.tmp"
  "$B/scorer" "$i" "$B/$arm.tmp" |grep 'valid: yes'
 done
) >"$log" 2>&1
grep -c "valid: yes" "$log"
grep '^checked ' "$log"|sort|uniq -c
