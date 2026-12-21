#!/bin/bash
set -u
cd "$(dirname "$0")"
. low_power_check.sh
export WORKERS=${WORKERS:-4}
passed=0
for step in slotcheck114 foldcheck115;do
  date -u
  bash "$step.sh" asan >"${step}_s.log" 2>&1
  echo "$step $?"
  tail -3 "${step}_s.log"
done
if grep -q '^Checked 8000 folding decisions' foldcheck115_s.log;then
  date -u;bash fold_study.sh >fold_study.log 2>&1
  echo "fold_study $?";tail -2 fold_study.log
fi
date -u
