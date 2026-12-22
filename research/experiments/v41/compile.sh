#!/bin/bash
set -eu
B=bin/v41_study
for arm in "$@";do
case "$arm" in
 v36d|v38_original|v40) src=versions/compact/$arm.cpp;;
 scorer) src=scorer/local_scorer.cpp;;
 *) src=$B/$arm.cpp;;
esac
g++ -std=c++23 -O3 -march=native -Wall "$src" -o "$B/$arm"
done
