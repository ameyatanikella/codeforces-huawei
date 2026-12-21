set -euo pipefail
cd "$(dirname "$0")"
app=../../tools/cf_local.py
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
source allow_failed.sh
source historical.sh
jobs=${WORKERS:-4}
history_fit residual_fit.py
test -s ../../tools/cfbench/profiles.json
for tag in deployed secondary;do
  if [ "$tag" = deployed ]; then config=../../tools/cfbench/profiles.json
  else config=families_residual.json;fi
  if [ ! -r "$D/runs/$tag/checksums.json" ]; then
    python3 "$app" generate "$D/cases/$tag" --seed 9530410141 --siblings 4 --suite "$config" -j "$jobs"
    python3 "$app" check "$D/cases/$tag" --deep --workers "$jobs"
    local_panel v20cf v36 v36b ../v36/release/v36c.cpp ../v36/release/v36d.cpp --tag "$tag" --inputs "$D/cases/$tag" --workers "$jobs" --shuffle 223117
  fi
  python3 "$app" verify "$tag" --workers "$jobs"
done
python3 residual_readout.py deployed secondary
