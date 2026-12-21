#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
arms=(studyc
 t0=attachslots:RUNS=0
 t1=attachslots:RUNS=5:EVERY=16384:SELECT=2
 t2=attachslots:RUNS=5:EVERY=16384:SELECT=0
 t3=attachslots:RUNS=5:EVERY=16384:SELECT=1
 t4=attachslots:RUNS=5:EVERY=16384:SELECT=6
 t5=attachslots:RUNS=5:EVERY=16384:SELECT=2:TEMP=0
 t6=attachslots:RUNS=5:EVERY=16384:SELECT=2:LENGTH=1
 t7=attachslots:RUNS=4:EVERY=4096:SELECT=2:COVER=36
 t8=attachslots:RUNS=6:EVERY=32768:SELECT=2
 t9=attachslots:RUNS=7:EVERY=65536:SELECT=2:COVER=92
 t10=attachslots:RUNS=5:EVERY=8192:SELECT=2:START=.15:END=.55
 t11=attachslots:RUNS=5:EVERY=8192:SELECT=2:START=.55:END=.95)
if [ "${1:-}" != '--dry' ];then
 grep -q 'Checked 4050 slot assignments' slotcheck114_s.log
fi
python3 cftrial.py attach01 7389146521 998671 "${arms[@]}" --baseline studyc "$@"
if [ "${1:-}" != '--dry' ];then
 for k in v36d v36c studyc;do python3 pairedc.py attach01 --control "$k";done
 python3 - <<'PY'
from factorc import analyze
analyze('attach01',dict(disabled=[('t0','studyc')],main=[('t1','t0')],weak_ends=[('t3','t2')],
    recent=[('t1','t3')],windows=[('t4','t1')],noise=[('t1','t5')],longer_runs=[('t1','t6')],
    more_runs=[('t8','t1'),('t9','t8')],first_half=[('t10','t11')],all_active=[('t'+str(i),'t0')for i in range(1,12)]))
PY
 python3 scatter_stats.py attach01
fi
