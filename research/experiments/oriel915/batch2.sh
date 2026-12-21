set -eu
D=research/experiments/oriel915
B=bin/oriel915
python3 $D/rings.py >$D/rings.build.log 2>&1 & ringid=$!
python3 $D/publish.py oriel01 >$D/oriel01.log 2>&1 & relid=$!
python3 $D/jrank.py jrank jthin jk >$D/jrank.build.log 2>&1 & jid=$!
wait $relid || tail -8 $D/oriel01.log
wait $ringid || tail -8 $D/rings.build.log
wait $jid || tail -8 $D/jrank.build.log
if test -x $B/oriel01; then
 p=$(ls bin/meridian/traits80315/*N*.in | head -1)
 /usr/bin/time -l $B/oriel01 <"$p" >$B/oriel01.answer 2>$D/oriel01.time
 $B/scorer "$p" $B/oriel01.answer
fi
if test -x $B/rings; then
 python3 $D/replay.py ring1 'flat64031:0,traits80315:0,s1217a:0,tight671293:0' .13 'rings:0+POST=1' 'rings:3+POST=1+H=5+GATE=.34' 'rings:6+POST=1+REACH=4+H=9' 'rings:2+POST=1+REACH=6+DEGREE=5+GATE=.4' || true
fi
if test -x $B/jrank; then
 python3 $D/bench.py joint1 'flat64031:1,traits80315:1,dag65037:1,tight671293:1' 1.25 kagu kagu:r lean thin jk:3 jrank:1 jrank:2 jrank:3 'jrank:3+DW=.45' jthin:3
 python3 $D/paired.py joint1 kagu,kagu:r
fi
