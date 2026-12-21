set -eu
bash defer.sh >defer.log 2>&1
bash stride.sh >stride.log 2>&1
bash tandem.sh >tandem.log 2>&1
bash fitverify.sh >fitverify.log 2>&1
bash interleave.sh >interleave.log 2>&1
