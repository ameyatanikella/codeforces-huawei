set -euo pipefail
D=research/experiments/mosaic
python3 "$D/report.py" mosaic100 market100 chronos100 |tee "$D/total.log"
bash "$D/verify.sh" |tee "$D/parity2.log"
shasum -a 256 versions/v38_original.cpp research/sources/solver_v38_original.cpp versions/{mosaic,arcmarket,chronos}.cpp research/sources/solver_{mosaic,arcmarket,chronos}.cpp > "$D/sha256.log"
