set -eu
D=research/experiments/oriel915
B=bin/oriel915
if test -x $B/rings; then
 python3 $D/replay.py ring1 'flat64031:0,traits80315:0,s1217a:0,tight671293:0' .13 'rings:0+POST=1' 'rings:3+POST=1+H=5+GATE=.34' 'rings:6+POST=1+REACH=4+H=9' 'rings:2+POST=1+REACH=6+DEGREE=5+GATE=.4' || true
fi
if test -x $B/jrank; then
 python3 $D/bench.py joint1 'flat64031:1,traits80315:1,dag65037:1,tight671293:1' 1.25 kagu kagu:r lean thin jk:3 jrank:1 jrank:2 jrank:3 'jrank:3+DW=.45' jthin:3
 python3 $D/paired.py joint1 kagu,kagu:r
fi
