#!/bin/bash
set -eu
dest=bin/v38_reconnect
for name in "$@";do
 case "$name" in
  v36d) src=versions/compact/v36d.cpp;;
  scorer) src=scorer/local_scorer.cpp;;
  *) src=$dest/$name.cpp;;
 esac
 g++ -std=c++20 -O3 -march=native -Wall "$src" -o "$dest/$name"
done
