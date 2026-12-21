set -eu
python3 archive.py >archive.log
p=$(mktemp -d /tmp/v27zip.XXXXXXXX)
unzip -qo ../../evidence/v27_evidence.zip -d "$p"
(
 cd "$p"
 shasum -a 256 -c SHA256SUMS >/dev/null
 cd research/experiments/v27
 bash replay.sh
) >extracted.log 2>&1
cat archive.log
grep '75 outputs' extracted.log
