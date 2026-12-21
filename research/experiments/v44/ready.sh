#!/bin/bash
# Offline fixed-work qualification, before the full timing trials.
set -euo pipefail
D=research/experiments/v44
B=bin/v44_study
R=research/results/v44
arms=(dualDefault cachedCompass balance44 fusion scarce44 early44)
items=()
echo "Comparing tokens"
for a in "${arms[@]}";do
 python3 "$D/same.py" "$B/$a.cpp" "$B/fixed_$a.cpp" |tail -2
 items+=("fixed_$a" "fixed_${a}_readable")
done
if [ "${SKIP_BUILD:-0}" != 1 ];then
printf '%s\n' "${items[@]}" | xargs -n1 -P2 bash "$D/compile.sh" 2>"$B/parityCompile.err"
fi
list=(counter)
for a in "${arms[@]}";do list+=("$a" "${a}_readable");done
python3 "$D/fixed_panel.py" parity1 "$B/dev" 524288 4 0 "${list[@]}" > "$R/parityRun.log"
python3 "$D/parity.py" parity1 v38_original "${arms[@]}" |tee "$R/parityCheck.log"
