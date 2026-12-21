#!/bin/bash
set -euo pipefail
D=research/experiments/v47
R=research/results/v47
bash "$D/response_check.sh" > "$R/response_check.log" 2>&1 &
p=$!
bash "$D/indexcheck.sh" > "$R/indexcheck.log" 2>&1 &
q=$!
bash "$D/grad_oracle.sh" > "$R/grad_oracle.log" 2>&1 &
r=$!
bash "$D/verify_grad.sh" > "$R/grad_verify.log" 2>&1 &
v=$!
for pid in "$p" "$q" "$r" "$v"; do
 wait "$pid" || echo "failure $pid"
done
for f in response_check indexcheck grad_oracle grad_verify;do
 tail -7 "$R/$f.log" |cut -c 1-166
done
