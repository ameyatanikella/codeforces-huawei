set -eu
for image in 82549aa8f90a 1a329d91cbe1; do
 docker run --rm --network none --platform linux/amd64 -i "$image" sh -ec 'cat >/tmp/relay.cpp;v=$(g++ -dumpfullversion);for standard in 20 23;do g++ -std=c++$standard -O2 -Wall -Wextra /tmp/relay.cpp -o /tmp/relay && echo "$v G++$standard passed" || exit 1;done' < versions/compact/relay.cpp &
 pids="${pids:-} $!"
done
for p in $pids;do wait "$p";done
