set -euo pipefail
D=research/experiments/altitude
tag=$1;shift
test ! -e "bin/cf_local/runs/$tag"
cmp "$D/repeat38.cpp" versions/compact/v38_original.cpp
python3 research/tools/cf_local.py run v38_original v36d "$D/repeat38.cpp" "$@" --mode screen --seconds 2.0 --inputs bin/cf_local/cases/contrast100 --std 23 --tag "$tag" --baseline v38_original -j 7 --no-control > "$D/$tag.run" 2>&1 || { tail -12 "$D/$tag.run" | cut -c1-135; exit 1; }
python3 research/experiments/quarry/analyze.py "$tag" detail >"$D/$tag.log"
head -8 "$D/$tag.log" |cut -c1-145
