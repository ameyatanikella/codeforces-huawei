set -euo pipefail
D=research/experiments/v45
R=research/results/v45
bash "$D/checkSpan.sh"
python3 "$D/report.py" spanConfirm spanShadow >"$R/span_report.log"
python3 "$D/panel.py" show spanConfirm spanShadow >"$R/span_scores.log"
python3 "$D/overlap.py" fresh shadow stress spanConfirm spanShadow >"$R/overlap.log"
python3 "$D/audit_results.py" support steering paths fresh shadow stress runs spanConfirm spanShadow >"$R/checked.log"
python3 "$D/checkStudy.py" spanConfirm spanShadow >"$R/integrity.log"
shasum -a 256 -c "$R/hashes.log"
shasum -a 256 -c "$R/span8.sha256"
cat "$R"/{span_scores,integrity}.log
