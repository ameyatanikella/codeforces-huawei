set -euo pipefail
D=research/experiments/mosaic
python3 "$D/report.py" mosaic100 market100 chronos100 choice100 |tee "$D/final.log"
python3 "$D/sanity.py" |tee "$D/rescored_final.log"
python3 research/experiments/quarry/equivalence.py chronochoice |tee "$D/parity3.log"
shasum -a 256 versions/compact/chronochoice.cpp research/sources/former_names/solver_chronochoice.cpp > "$D/choice_sha256.log"
