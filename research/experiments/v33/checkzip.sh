#!/bin/bash
set -euo pipefail
python3 savepack.py >archive.log
p=$(mktemp -d /tmp/v33zip.XXXXXXXX)
echo "$p"
unzip -qo ../../evidence/v33_evidence.zip -d "$p"
(cd "$p"
 shasum -a 256 -c SHA256SUMS >/dev/null
 cd research/experiments/v33
 unset BINDIR
 bash replay.sh
) >extracted.log 2>&1
cat archive.log
grep -E 'independently|exact gap' extracted.log
