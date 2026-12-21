set -euo pipefail
while [ ! -s paired_default.log ] || ! tail -1 final.log |grep -q 2026;do sleep 2;done
bash s13.sh >log13 2>&1
