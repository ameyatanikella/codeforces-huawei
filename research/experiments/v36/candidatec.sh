#!/bin/bash
# Build the readable and compact forms from a hashed recipe. All files stage under bin.
set -euo pipefail
unset ROUTE_TL ROUTE_RNG
source low_power_check.sh
CXX=${CXX:-g++}
for name in "$@";do
  python3 candidatec.py "$name"
  python3 candidatec.py --verify "$name"
  src="$D/candidatec/$name.cpp"
  orig="$D/candidatec/readable_$name.cpp"
  for std in 20 23;do
    "$CXX" -O3 -march=native -std=c++$std -Wall "$src" -o "$D/candidatec/${name}_$std"
  done
  "$CXX" -O3 -march=native -std=c++20 -Wall "$orig" -o "$D/candidatec/readable_$name"
  for test in ../../tests/ex/*.in;do
    for form in "${name}_20" "${name}_23" "readable_$name";do
      log="$D/candidatec/$(basename "$test")_${form}"
      "$D/candidatec/$form" <"$test" >"$log.out" 2>"$log.err"
      test ! -s "$log.err"
      "$D/score" "$test" "$log.out" >"$log.score"
      grep 'points:' "$log.score"
    done
  done
  bash audit36.sh "$name" "${SANITIZE:-normal}"
done
