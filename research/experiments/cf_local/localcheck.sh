#!/bin/bash
# Run after the calibration queue is idle.
set -euo pipefail
cd "$(dirname "$0")"
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
app=../../tools/cf_local.py
python3 ../../tools/cf_gnu.py --tag compatibility --inputs "$D/cases/smoke" --report
python3 ../../tools/cf_gnu.py --tag public --inputs ../../tests/ex --report
python3 "$app" verify smoke20tracked --workers 3
python3 "$app" verify legacyTest --workers 2
python3 negative.py legacyTest
