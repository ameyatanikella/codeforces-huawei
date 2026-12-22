#!/bin/bash
# Check GNU compatibility in the cached Linux x86-64 image used by cf_local.
set -euo pipefail
src=$1
std=${2:-c++20}
case "$std" in c++20|c++23) ;; *) exit 2 ;; esac
stage="$PWD/bin/v42_study/${3:-gnu}"
mkdir -p "$stage"
cp "$src" "$stage/submission.cpp"
cp versions/compact/v38_original.cpp "$stage/original.cpp"
cp versions/compact/v36d.cpp "$stage/reference.cpp"
cp research/tests/ex/*.in "$stage/"
cp scorer/local_scorer.cpp "$stage/scorer.cpp"
docker run --platform linux/amd64 --rm --pull=never --network=none --read-only --cap-drop=ALL --security-opt=no-new-privileges --pids-limit=32 --tmpfs /tmp:exec,size=650m --mount "type=bind,source=$stage,target=/src,readonly" --workdir=/tmp docker.io/library/gcc@sha256:1a329d91cbe1d4b38053041a5f5606b428f3d9ff851592eaf968e0286df32c4b sh -ec '
 g++ -dumpfullversion
 g++ -std=c++23 -O2 /src/scorer.cpp -o scorer
 for a in original reference submission;do
  g++ -std="$1" -static -O2 -Wall /src/$a.cpp -o $a
  for i in /src/ex*.in;do
   echo "$a $i"
   ./$a <"$i" >order
   ./scorer "$i" order
  done
 done
' sh "$std"
