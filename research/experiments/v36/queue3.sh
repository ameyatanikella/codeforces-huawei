set -eu
bash standard1.sh >sfirst.log 2>&1
bash promote.sh >promote.log 2>&1
bash radial.sh >radial.log 2>&1
