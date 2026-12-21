#!/bin/bash
set -eu
D=research/experiments/v44
R=research/results/v44
B=bin/v44_study
tag=$1; shift
check=()
items=()
probes=(counter)
for i in "$@";do
 check+=("$B/$i.cpp" "$B/fixed_$i.cpp")
 items+=("$i" "fixed_$i" "fixed_${i}_readable")
 probes+=("$i" "${i}_readable")
done
python3 "$D/same.py" "${check[@]}" >"$R/$tag.tokens"
if [ "${SKIP_BUILD:-0}" != 1 ]; then
 printf '%s\n' "${items[@]}" | xargs -n1 -P3 bash "$D/compile.sh" 2>"$B/$tag.err"
fi
python3 "$D/fixed_panel.py" "$tag" "$B/dev" 786432 4 2 "${probes[@]}" >"$R/$tag.log"
python3 "$D/parity.py" "$tag" v38_original "$@" |tee "$R/$tag.parity"
