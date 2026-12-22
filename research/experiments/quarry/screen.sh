set -eu
D=research/experiments/quarry
tag=${1:-quarry100}
case "$tag" in *[!A-Za-z0-9_-]*) exit 2;; esac
test ! -e "bin/cf_local/runs/$tag"
cmp $D/repeat38.cpp versions/compact/v38_original.cpp
cmp $D/original.cpp research/sources/former_names/solver_v36c.cpp
python3 research/tools/cf_local.py run v38_original v36d $D/repeat38.cpp v36c quarry strata36 --inputs bin/cf_local/cases/s1217a --std 23 --tag "$tag" --baseline v38_original -j 9 --no-control > "$D/$tag.log" 2>&1 || { tail -18 "$D/$tag.log" |cut -c1-150; exit 1; }
tail -10 "$D/$tag.log"
