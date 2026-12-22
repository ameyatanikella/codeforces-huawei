set -e
D=research/experiments/sparrow
python3 "$D"/timetable.py
bash "$D"/compile.sh timetable
python3 -u "$D"/timetable_test.py
if test -n "${VERIFY_SWAPS:-}" || ! test -e bin/sparrow/swap_verify.log; then
 if bash "$D"/swap_verify.sh >bin/sparrow/swap_verify.log 2>&1; then
  echo "Verified optimized swaps"
 else
  tail -10 bin/sparrow/swap_verify.log
 fi
fi
