#!/bin/bash
set -eu
D=research/experiments/v42
B=bin/v42_study
R=research/results/v42
python3 "$D"/build.py "release:$1"
bash "$D"/compile.sh release release_readable
wc -lc "$B"/release.cpp
python3 "$D"/check.py "$B"/release_readable.cpp >"$R"/sanitizer.log
if grep -q 'nextSoft' "$B"/release_readable.cpp;then
 python3 "$D"/soft_test.py "$B"/release_readable.cpp >"$R"/soft_test.log
 cat "$R"/soft_test.log
fi
D="$B" bash research/experiments/v36/checkwin.sh release
python3 "$D"/verify.py "$B"/release_readable.cpp "$B"/release.cpp "${@:2}" >"$R"/fixed.log
cat "$R"/sanitizer.log "$R"/fixed.log
