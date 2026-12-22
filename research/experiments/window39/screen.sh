set -eu
D=research/experiments/window39
tag=${1:-window39c100}
test ! -e "bin/cf_local/runs/$tag"
cmp research/experiments/quarry/repeat38.cpp versions/compact/v38_original.cpp
python3 research/tools/cf_local.py run v38_original v36d research/experiments/quarry/repeat38.cpp v39b v39c_width26 --mode screen --seconds 2.0 --inputs bin/cf_local/cases/s1217a --std 23 --tag "$tag" --baseline v38_original -j 9 --no-control > "$D/$tag.log" 2>&1 || { tail -20 "$D/$tag.log" |cut -c1-155; exit 1; }
tail -9 "$D/$tag.log"
