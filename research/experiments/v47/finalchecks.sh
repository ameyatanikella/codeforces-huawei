#!/bin/bash
set -euo pipefail
D=research/experiments/v47
R=research/results/v47
bash "$D/response_check.sh" > "$R/response_check.log" 2>&1 &
p=$!
bash "$D/revprice_indexcheck.sh" > "$R/indexcheck.log" 2>&1 &
q=$!
bash "$D/revprice_oracle.sh" > "$R/revprice_oracle.log" 2>&1 &
r=$!
bash "$D/verify_revprice.sh" > "$R/revprice_verify.log" 2>&1 &
v=$!
failed=0
for pid in "$p" "$q" "$r" "$v"; do
 if ! wait "$pid"; then echo "failure $pid"; failed=1; fi
done
for f in response_check indexcheck revprice_oracle revprice_verify;do
 tail -7 "$R/$f.log" |cut -c 1-166
done
exit "$failed"
