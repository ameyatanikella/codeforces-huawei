set -eu
D=research/experiments/oriel915
B=bin/oriel915
python3 $D/segments.py >$D/segments.build.log 2>&1 & a=$!
python3 $D/cruise.py >$D/cruise.log 2>&1 & b=$!
python3 $D/scent.py >$D/scent.log 2>&1 & c=$!
python3 $D/focus.py >$D/focus.log 2>&1 & d=$!
python3 $D/orbit.py build >$D/orbit.build.log 2>&1 & e=$!
wait $e || tail -8 $D/orbit.build.log
wait $b || tail -8 $D/cruise.log
wait $c || tail -8 $D/scent.log
wait $d || tail -8 $D/focus.log
if wait $a; then
 python3 $D/replay.py seg1 'dag65037:0,traits80315:0,flat64031:0,open4972:0,tight671293:0,budget23481:1' .22 'replay:-1' 'segments:1' 'segments:7+W=480+HOP=4+DEP=14' 'segments:4+W=110+SPAN=53' 'segments:7+POST=1+SPAN=125' || tail -3 $D/segments.build.log
else tail -9 $D/segments.build.log;fi
SUITE='order30256:1,high31579:0,wide38681:2,shared26077:1,spread90531:0,links36301:1,finalist:1,coherent01:2'
EXTRA=''
if test -x $B/cruise;then EXTRA="$EXTRA cruise";fi
python3 $D/bench.py hold2 "$SUITE" 2.50 kagu dunlin kagu:r dunlin:r hot31 hot11 $EXTRA lean
python3 $D/reliability.py hold2 hot31 hot11 $EXTRA lean
