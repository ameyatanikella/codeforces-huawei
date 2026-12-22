set -eu
D=research/experiments/quarry
tag=${1:-contrast100}
case "$tag" in *[!A-Za-z0-9_-]*) exit 2;; esac
test ! -e "bin/cf_local/runs/$tag"
cmp $D/repeat38.cpp versions/compact/v38_original.cpp
cat $D/contrast_size.log
python3 research/tools/cf_local.py run v38_original v36d $D/repeat38.cpp v36c strata36 contrast36_450 --siblings 4 --seed 488936170 --std 23 --tag "$tag" --baseline v38_original -j 9 --no-control > "$D/$tag.log" 2>&1 || { tail -15 "$D/$tag.log" |cut -c1-150; exit 1; }
tail -10 "$D/$tag.log"
python3 "$D/analyze.py" "$tag" detail >"$D/$tag-final.log"
