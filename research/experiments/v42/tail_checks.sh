#!/bin/bash
# Run the cached GNU image first and keep it separate from the timings.
set -eu
D=research/experiments/v42
B=bin/v42_study
R=research/results/v42
cmp versions/compact/v42b.cpp "$B"/tail.cpp
cmp research/sources/former_names/solver_v42b.cpp "$B"/tail_readable.cpp
shasum -a 256 -c "$R"/tail_hashes.log
bash "$D"/gnu.sh "$B"/tail.cpp c++23 gnutail >"$R"/tail_gnu23.log 2>"$B"/gnutail_warnings.txt
grep -E 'warning:|[[:space:]]inlined from .*lift' "$B"/gnutail_warnings.txt | cut -c1-200 >"$R"/tail_warnings.log || :
grep -E '^/src/submission|^.*warning:.*array-bounds' "$R"/tail_warnings.log || :
tail -12 "$R"/tail_gnu23.log
