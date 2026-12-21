#!/bin/bash
set -euo pipefail
export BINDIR=${BINDIR:-/tmp/ic23}
sed -e 's/str(float(tl)\*float(env.get("DOSE",1)))/str(float(tl)*(.85 if b=="v23" else 1.))/g' bench.py >slow.py
grep -q '85 if b' slow.py
python3 slow.py slow.csv 2 v20,v22,v23 69031 "$BINDIR"/proxy[46]/*.in
python3 stats.py slow.csv
