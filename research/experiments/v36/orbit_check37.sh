#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
python3 guard37.py bash orbit_pre37.sh >../v37/crown37examples.log 2>&1
python3 -u screen37.py crown37first 5926371401 141758 crown37 v37b --workers 6 --siblings 4 >../v37/crown37first.log 2>&1
python3 -u screen37.py crown37shh 0 316548 crown37 v37b --workers 3 --engine project --mode release --inputs ../research_v20/bench_shadow_holdout >../v37/crown37shh.log 2>&1
