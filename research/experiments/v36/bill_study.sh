#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
bash build.sh billfit
python3 - <<'PY'
import os
from pathlib import Path
p=Path(os.environ['D'])/'test_joint_bill.cpp'
p.write_text(Path('audit36.cpp').read_text().split('static void inspectSmall()')[0]+Path('check_bill.inc').read_text())
PY
g++ -O3 -march=native -std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/billfit.cpp\"" "$D/test_joint_bill.cpp" -o "$D/test_joint_bill"
"$D/test_joint_bill"
python3 bill_read.py
