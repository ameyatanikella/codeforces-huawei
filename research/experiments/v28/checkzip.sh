set -eu
python3 archive.py >archive.log
p=$(mktemp -d /tmp/v28zip.XXXXXXXX)
unzip -qo ../../evidence/v28_evidence.zip -d "$p"
(
 cd "$p"
 shasum -a 256 -c SHA256SUMS >/dev/null
 cd research/experiments/v28
 bash replay.sh
) >extracted.log 2>&1
cat archive.log
grep '75 outputs' extracted.log
