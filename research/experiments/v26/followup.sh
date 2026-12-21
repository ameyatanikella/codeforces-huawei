set -eu
export BINDIR="${BINDIR:-/tmp/ic26}"
unset ROUTE_TL ROUTE_RNG LOG DOSE
python3 - <<'PY'
from pathlib import Path
s=Path('fresh.py').read_text().replace('260320473','265292631').replace('range(4)','range(2)').replace("f'proxy{r}'","f'proxyB{r}'")
Path('fresh_b.py').write_text(s)
PY
python3 fresh_b.py
python3 shift.py 26041 4
python3 bench.py comparison.csv 1.90 v20,v25,v26,noRepair 12345 "$BINDIR"/proxyB*/*.in "$BINDIR"/world26041/*/*.in
python3 followup.py |tee comparison.log
