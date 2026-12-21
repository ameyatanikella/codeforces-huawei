set -euo pipefail
source low_power_check.sh
python3 cftrial.py seq01 738514902 734362 studyc s0=sequencewalk:USES=0 s1=sequencewalk:USES=1 s2=sequencewalk:USES=2 s3=sequencewalk:USES=3 s4=sequencewalk:USES=4 s5=sequencewalk:USES=7 s6=sequencewalk:USES=3:FORM=14 s7=sequencewalk:USES=1:AMOUNT=.55 s8=sequencewalk:USES=6 "$@"
if [[ "${1:-}" != '--dry' ]];then
 python3 pairedc.py seq01 --control studyc --arms s0 s1 s2 s3 s4 s5 s6 s7 s8
 python3 - <<'PY'
from factorc import analyze
analyze('seq01',{'cost':[('s0','studyc')],'joint':[('s3','s6')],'weak':[('s1','s0'),('s3','s2'),('s5','s8')],
    'scheduling':[('s2','s0'),('s3','s1'),('s8','s4')],'blocks':[('s4','s0'),('s5','s3'),('s8','s2')],
    'mixed':[('s7','s0')],'all':[('s5','s0')]})
PY
fi
