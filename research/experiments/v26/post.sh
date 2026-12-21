set -euo pipefail
export BINDIR=/tmp/ic26
unset ROUTE_RNG ROUTE_TL LOG DOSE
while [ ! -e "$BINDIR"/time.out ] || [ $(grep -c '^Mon Dec ' final.log) -lt 3 ];do sleep 2;done
bash mirror.sh
