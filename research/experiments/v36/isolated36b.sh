set -euo pipefail
p=$(mktemp -d "${TMPDIR:-/tmp}/proof36b.XXXXXXXX")
echo "$p"
unzip -q ../../evidence/v36b_evidence.zip -d "$p"
cd "$p"
shasum -a 256 -c SHA256SUMS > hashes.log
wc -l hashes.log
WORKERS=6 bash research/experiments/v36/replay36b.sh scores
