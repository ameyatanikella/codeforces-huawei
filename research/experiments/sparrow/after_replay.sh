set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
if ! python3 "$D"/carve_witness.py; then echo 'Check Carve audit'; fi
if ! bash "$D"/external_work_scores.sh || ! python3 "$D"/calibration_update.py; then echo "Check calibration";fi
for job in redwing_start solstice_start redwing_forecast skein_start inlay_start cordage_start palisade_start riprap_start; do
 echo "$job beginning"
 if bash "$D"/"$job".sh > "$B"/"$job".log 2>&1; then
  echo "$job done"
 else
  echo "$job failed"
  tail -16 "$B"/"$job".log
 fi
done
