#!/bin/bash
set -eu
D=research/experiments/v43
R=research/results/v43
B=bin/v43_study
for suffix in '' .cpp _readable _readable.cpp;do cp -n "$B/primary$suffix" "$B/release$suffix";cmp "$B/primary$suffix" "$B/release$suffix";done
cp -n "$B/release.cpp" versions/compact/v43.cpp
cp -n "$B/release_readable.cpp" research/sources/former_names/solver_v43.cpp
cp -n "$B/release" bin/v43
cmp "$B/release.cpp" versions/compact/v43.cpp
cmp "$B/release_readable.cpp" research/sources/former_names/solver_v43.cpp
cmp "$B/release" bin/v43
wc -lc versions/compact/v43.cpp
diff -u research/sources/former_names/solver_v38_original.cpp research/sources/former_names/solver_v43.cpp >"$D"/relative_to_original.diff || test "$?" = 1
shasum -a 256 versions/compact/v38_original.cpp versions/compact/v36d.cpp versions/compact/v43.cpp research/sources/former_names/solver_v43.cpp >"$R"/hashes.log
shasum -a 256 -c "$R"/hashes.log
