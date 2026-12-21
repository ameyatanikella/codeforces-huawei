set -eu
D=research/experiments/oriel915
python3 $D/hot.py 1 3 7 11 19 31 >$D/hot.log 2>&1 & a=$!
python3 $D/levy.py >$D/levy.log 2>&1 & b=$!
python3 $D/margins.py >$D/margins.log 2>&1 & c=$!
python3 $D/method.py >$D/method.log 2>&1 & f=$!
python3 $D/retrace.py >$D/retrace.log 2>&1 & g=$!
wait $b || tail -7 $D/levy.log
wait $c || tail -7 $D/margins.log
wait $f || tail -6 $D/method.log
wait $g || tail -6 $D/retrace.log
if wait $a; then
FILTER=3,4,6,8,10,11,14,17,20,23 python3 $D/bench.py speed2 'flat64031:0,s1217a:2,dag2573:0' 1.7 kagu dunlin lean hot1 hot3 hot7 hot11 hot19 hot31
python3 $D/iterations.py speed2
else tail -9 $D/hot.log;fi
if test -x bin/oriel915/method;then
 FILTER=1,3,4,5,6,8,10,12,13,14,17,18,19,23,25 python3 $D/bench.py methods 'flat64031:0,s1217a:1,dag2573:0,traits80315:1,loose41137:0,tight671293:0' 2.46 method
fi
python3 $D/bench.py marg1 'high611413:1,traits36411:1,dag65037:1,wide38681:0' 2.02 kagu dunlin lean levy:1 levy:3 'levy:7+WT=.78+FIX=.65' 'levy:7+WT=.32' margins:1 margins:3 'margins:7+WT=.7' 'margins:3+WT=.95+MIX=.82' 'margins:17+MIX=.3' 'margins:11+MIX=.5'
python3 $D/compare.py marg1
