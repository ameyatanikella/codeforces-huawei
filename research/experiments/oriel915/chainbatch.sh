set -eu
D=research/experiments/oriel915
B=bin/oriel915
python3 $D/deck.py >$D/deck.build.log 2>&1 & id1=$!
python3 $D/root.py >$D/root.build.log 2>&1 & id2=$!
python3 $D/micro.py >$D/micro.build.log 2>&1 & id3=$!
wait $id1 || tail -6 $D/deck.build.log
wait $id2 || tail -6 $D/root.build.log
wait $id3 || tail -6 $D/micro.build.log
if test -x $B/micro;then
 FILTER=3,6,9,11,14,15,17,19,23,25 python3 $D/bench.py micro1 'flat64031:1,traits36411:0,dag4147:1,tight671293:1,s1217a:1' 1.5 micro
 python3 $D/mstats.py micro1 flat traits dag tight s1217
fi
python3 $D/bench.py hold1 'loose41137:1,spread90531:2,dag2573:2,high611413:1,s1217a:3,budget23481:1' 2.4 kagu:r2 dunlin dunlin:r 'tri:3+REACH=1+TOP=2+NEXT=24' 'guide:5+COST=-.08'
python3 $D/compare.py hold1 oriel01@2.445 oriel02@2.445 lean 'tri:3+REACH=1+TOP=2+NEXT=24' 'guide:5+COST=-.08'
if test -x $B/deck; then
 python3 $D/replay.py deck1 'flat64031:0,traits80315:0,dag65037:0,tight671293:0,open4972:0' .18 'deck:1+POST=1' 'deck:4+POST=1+W=6' 'deck:3+POST=1+W=4+LEN=2' 'deck:12+POST=1+W=5+LEN=6' || true
fi
if test -x $B/root; then
 python3 $D/bench.py root1 'flat19413:0,traits36411:2,dag4147:1,loose31973:1' 1.9 kagu dunlin lean root:3 'root:0+RATE=64' 'root:4+RATE=16' 'root:4+RATE=4+SAMP=12' 'root:3+RATE=8' 'root:0+RATE=220+HT=.66' 'root:3+RATE=80+HT=.25'
 python3 $D/compare.py root1
fi
