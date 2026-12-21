#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export WORKERS=${WORKERS:-4}
source low_power_check.sh
test -f ../../tools/cfbench/profiles.json
(
  cd ../cf_local
  python3 validate_report.py
  python3 check_report.py
  export D="$PWD/../../../bin/cf_local"
  source historical.sh
  history_fit change_signal.py both >signal_both.log
)
bash next36.sh check_new coherent submission_holdout_d regression_d related compact2 bill_study
