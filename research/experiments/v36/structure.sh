set -euo pipefail
source low_power_check.sh
if [ "${1:-}" != --dry ];then
 grep -Eq '^Verified [0-9]+ small decisions' intervalcheck.log
 grep -q '^Compared 5980 ' pivotcheck.log
 grep -q 'Reverse ' forwardcheck.log
 grep -q '29450 cases' binarycheck.log
fi
arms=(studyc mappedc partc
      q1=pairc q2=pairc:DIR=2 q3=pairc:DIR=3
      j1=pivotc j2=pivotc:SIDES=2 j3=pivotc:BEGIN=.59:EVERY=1024
      r1=rowc r2=rowc:WIDTH=10:EVERY=16384:SPAN=48:HEAT=0 r3=rowc:WIDTH=21:EVERY=65536:SPAN=135:BEGIN=.5:HEAT=.8)
python3 cftrial.py structure01 8034519317 643301 "${arms[@]}" --baseline studyc --siblings 2 --suite ../cf_local/families_lock.json "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py structure01 --control v36c
 python3 pairedc.py structure01 --control studyc
 python3 structural.py structure01
fi
