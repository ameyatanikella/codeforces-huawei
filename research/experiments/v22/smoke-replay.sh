set -euo pipefail
folder="$(mktemp -d /tmp/v22archive.XXXXXXXX)"
echo "$folder"
unzip -q ../../evidence/v22_evidence.zip -d "$folder"
cd "$folder"
shasum -c SHA256SUMS.txt > checksums.log
bash research/experiments/v22/replay-final.sh smoke > run.log 2>&1
tail -14 run.log
