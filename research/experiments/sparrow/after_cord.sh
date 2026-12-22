set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
for step in windward_start onward_start undertow_start hitch_start palisade_start leash_start stitch_start caravan_start pocket_start lattice_start freight_start seaway_start solstice_reserve; do
 echo "Begin $step"
 date -u
 if bash "$D"/"$step".sh >"$B"/"$step".log 2>&1; then
  echo "Done $step"
 else
  echo "Failure in $step"
  tail -14 "$B"/"$step".log
 fi
done
