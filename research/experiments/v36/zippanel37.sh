#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
export WORKERS=${WORKERS:-6}
unset ROUTE_TL ROUTE_RNG
bash build.sh zipctrl37 ziptest37
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D']);h=Path('audit36.cpp').read_text()
(D/'check_zip.cpp').write_text(h[:h.index('static void inspectSmall()')]+Path('../v37/check_zip.inc').read_text())
PY
for flags in '-O3 -march=native' '-O1 -fsanitize=address,undefined -fno-sanitize-recover=all';do
 g++ -std=c++20 $flags -DPACKED_FIELDS -DSOLVER="\"$D/ziptest37.cpp\"" "$D/check_zip.cpp" -o "$D/check_zip"
 "$D/check_zip"
done
opts=(ZIPROWS=0 ZIPROWS=24 ZIPROWS=64 ZIPROWS=96 ZIPROWS=192 ZIPROWS=384 ZIPROWS=1024 ZIPROWS=1680 ZIPH=1 ZIPH=2 ZIPH=3 ZIPH=9 ZIPH=16 ZIPPER=4 ZIPPER=24:ZIPADD=512 ZIPPER=64:ZIPROWS=512:ZIPADD=1600)
python3 testzip37.py zip37first ledger 1.1 "${opts[@]/#/ziptest37:}"
