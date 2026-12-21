set -eu
D=research/experiments/v42
B=bin/v42_study
R=research/results/v42
python3 "$D"/tail.py 6 72
bash "$D"/compile.sh tail tail_readable
D="$B" bash research/experiments/v36/checkwin.sh tail
python3 "$D"/check.py "$B"/tail_readable.cpp >"$R"/tail_sanitizer.log
python3 "$D"/verify.py "$B"/tail_readable.cpp "$B"/tail.cpp >"$R"/tail_fixed.log
cat "$R"/tail_sanitizer.log "$R"/tail_fixed.log
