#!/bin/bash
set -euo pipefail
D=research/experiments/v43
B=bin/v43_study
R=research/results/v43
bash "$D"/gnu.sh versions/compact/v43.cpp c++23 >"$R"/gnu23.log 2>"$B"/gnu_warnings.txt
grep -E 'warning:|[[:space:]]inlined from .*lift' "$B"/gnu_warnings.txt |cut -c1-240 >"$R"/warnings.log || :
tail -5 "$R"/warnings.log
tail -12 "$R"/gnu23.log
