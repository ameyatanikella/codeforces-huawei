#!/bin/bash
# Offline smoke check with GNU C++23, GCC 14.2.0, Linux x86-64.
set -euo pipefail
B=bin/v45_study
R=research/results/v45
stage="$PWD/$B/gnu"
mkdir -p "$stage/src" "$stage/out"
img=gcc@sha256:82549aa8f90ada3236a8be70c74543132a76662ef33f0c3271ed802b81584a82
cp versions/compact/v38_original.cpp versions/compact/v36d.cpp "$stage/src"
cp research/tests/ex/ex*.in "$stage/src"
cp scorer/local_scorer.cpp "$stage/src/scorer.cpp"
for arm in "$@";do
 cp "$B/$arm.cpp" "$stage/src/$arm.cpp"
done
options=(--platform linux/amd64 --rm --pull=never --network=none --read-only --cap-drop=ALL --security-opt=no-new-privileges --pids-limit=32 --cpus=1 --memory=900m --tmpfs /tmp:exec,size=450m --mount "type=bind,source=$stage/src,target=/src,readonly" --workdir=/tmp)
for arm in scorer v38_original v36d "$@";do
 src="$stage/src/$arm.cpp"
 key=$(shasum -a 256 "$src" | cut -d' ' -f1)
 if ! [ -s "$stage/out/$arm" ] || [ "$(cat "$stage/out/$arm.sha256" 2>/dev/null || :)" != "$key" ];then
  echo "Building $arm"
  docker run "${options[@]}" "$img" sh -ec 'g++ -std=c++23 -O2 -Wall -static "/src/$1.cpp" -o a && cat a' sh "$arm" > "$stage/out/$arm.new" 2> "$stage/out/$arm.err"
  chmod u+x "$stage/out/$arm.new"
  mv "$stage/out/$arm.new" "$stage/out/$arm"
  echo "$key" > "$stage/out/$arm.sha256"
 fi
done
docker run "${options[@]}" --mount "type=bind,source=$stage/out,target=/bin44,readonly" "$img" sh -ec '
 g++ -dumpfullversion
 for arm in v38_original v36d "$@";do
  for input in /src/ex*.in;do
   echo "$arm $input"
   /bin44/"$arm" < "$input" > /tmp/order
   /bin44/scorer "$input" /tmp/order
  done
 done
' sh "$@"
