set -euo pipefail
D=research/experiments/freeprefix
tag=${1:-reservoir100}
test ! -e bin/cf_local/runs/"$tag"
python3 "$D/freeze.py"
python3 research/experiments/v36/packseq.py research/sources/former_names/solver_reservoir.cpp versions/compact/reservoir.cpp |tee "$D/packed.log"
cmp versions/compact/v38_original.cpp research/experiments/quarry/repeat38.cpp
python3 research/tools/cf_local.py run v38_original v36d research/experiments/quarry/repeat38.cpp v39b reservoir --mode screen --seconds 2.0 --inputs bin/cf_local/cases/s1217a --std 23 --tag "$tag" --baseline v38_original -j 9 --no-control >"$D/$tag.log" 2>&1 || { tail -14 "$D/$tag.log" |cut -c1-140; exit 1; }
python3 research/experiments/quarry/analyze.py "$tag" detail >"$D/$tag.summary"
grep -E '^v[0-9]|^repeat|^reservoir' "$D/$tag.summary"
