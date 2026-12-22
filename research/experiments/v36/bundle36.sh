set -euo pipefail
diff -u ../../sources/former_names/solver_v27b.cpp ../../sources/former_names/solver_v36.cpp > v36.diff || test "$?" -eq 1
python3 archive36.py
bash isolated36.sh >isolated36.log 2>&1
tail -4 isolated36.log
