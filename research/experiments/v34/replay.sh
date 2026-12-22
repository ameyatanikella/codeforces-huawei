set -euo pipefail
p=$(mktemp -d /tmp/v34proof.XXXXXXXX)
echo "$p"
unzip -q ../../evidence/v34_evidence.zip -d "$p"
cd "$p"
shasum -a 256 -c SHA256SUMS > /dev/null
cd research/experiments/v34
export BINDIR=$(mktemp -d /tmp/v34data.XXXXXXXX)
shasum -a 256 -c freeze.sha256
python3 pack.py
cmp compact.cpp ../../../versions/compact/v34.cpp
cmp release.cpp ../../sources/former_names/solver_v34.cpp
python3 audit.py
python3 stats.py trial_fair normal_fair
cmp comparison.csv ../../results/scorecards/v34_comparison.csv
cmp holdout.csv ../../results/scorecards/v34_holdout.csv
python3 bench_test.py
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o "$BINDIR/score"
python3 panels.py 1 2
ORDERS=orders python3 verify.py
echo 'Archive replay passed'
