set -eu
bash tandem.sh >tandem.log 2>&1
bash fitverify.sh >fitverify.log 2>&1
bash tempo.sh >tempo.log 2>&1
bash interleave.sh >interleave.log 2>&1
