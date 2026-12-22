set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/twill_verify.py
for job in external_start timetable_start pentad_start thermal_start; do
 echo "$job beginning"
 if /usr/bin/caffeinate -i bash "$D"/"$job".sh > "$B"/"$job".log 2>&1; then
  echo "$job done"
 else
  echo "$job failed"
  tail -10 "$B"/"$job".log
 fi
done
