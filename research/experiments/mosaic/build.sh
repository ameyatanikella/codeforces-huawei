set -eu
D=research/experiments/mosaic
pids=''
for tag;do
 case "$tag" in
 v38) src=versions/compact/v38_original.cpp ;;
 v36d) src=versions/compact/v36d.cpp ;;
 *) python3 "$D/build.py" "$tag"; src=bin/mosaic/$tag.cpp ;;
 esac
 clang++ -std=c++23 -O3 -march=native "$src" -o "bin/mosaic/$tag" &
 pids="$pids $!"
done
for p in $pids;do wait "$p";done
