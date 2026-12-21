#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
arms=(studyc
 f0=foldback:PULL=0
 f1=foldback
 f2=foldback:MASS=6
 f3=foldback:MASS=1:PULL=1
 f4=foldback:PULL=1
 f5=foldback:PERTURB=0
 f6=foldback:FOCUS=0
 f7=foldback:FIRST=.12:LAST=.54:PERIOD=4096
 f8=foldback:FIRST=.54:LAST=.96:PERIOD=4096
 f9=foldback:REGION=28:PULL=4:MASS=8:PERIOD=2048
 f10=foldback:REGION=108:PULL=8:MASS=22:PERIOD=32768
 f11=foldback:DIRECTION=0
 f12=foldback:DIRECTION=1)
if [ "${1:-}" != '--dry' ];then
 grep -q '^Checked 8000 folding decisions' foldcheck115_s.log
 grep -q '^0.83 2 168 ' fold_study.log
fi
python3 cftrial.py fold01 6658523170 973586 "${arms[@]}" --baseline studyc "$@"
if [ "${1:-}" != '--dry' ];then
 for k in v36c v36d studyc;do python3 pairedc.py fold01 --control "$k";done
 python3 - <<'PY'
from factorc import analyze
analyze('fold01',dict(idle=[('f0','studyc')],full=[('f1','f0')],capacity=[('f1','f2')],
 separate=[('f4','f3')],runs=[('f1','f4')],noise=[('f1','f5')],focus=[('f1','f6')],
 early=[('f7','f8')],size=[('f10','f9')],orientation=[('f11','f12')],mixed=[('f1','f11'),('f1','f12')],
 average=[('f'+str(i),'f0')for i in range(1,13)]))
PY
 python3 folding_stats.py fold01
fi
