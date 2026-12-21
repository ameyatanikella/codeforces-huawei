set -euo pipefail
for p in research/tests/ex/*.in bin/cf_local/cases/s1217a/p{03,05,10,13,15,23}_s00*.in;do
 echo "${p##*/}"
 TRACE=1 CHECK=1 ROUTE_TL=.23 bin/relay/"$1" <"$p" >bin/relay/order
 bin/scorer "$p" bin/relay/order|tail -1
done
