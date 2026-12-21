set -eu
D=research/experiments/oriel915
B=bin/oriel915
PY=/Users/ameya/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/bin/python
python3 $D/splice.py check >$D/splice0.log 2>&1 & a=$!
python3 $D/splice.py live >$D/splice.log 2>&1 & b=$!
python3 $D/parcels.py >$D/parcels.log 2>&1 & pp=$!
python3 $D/blend.py >$D/blend.log 2>&1 & bf=$!
wait $bf || tail -9 $D/blend.log
wait $pp || tail -10 $D/parcels.log
wait $b || tail -10 $D/splice.log
if wait $a;then
 python3 $D/replay.py span1 'dag65037:0,traits80315:0,flat64031:0,open4972:0,tight671293:0,budget23481:1' .20 'splice0:0' 'splice0:0+SPAN=500+K=60+LEN=8' 'splice0:0+POST=1+SPAN=500+K=50+LEN=8' || tail -4 $D/splice0.log
else tail -7 $D/splice0.log;fi
if test -x $B/blend;then
 python3 $D/replay.py blend1 'dag65037:0,traits80315:0,flat64031:0,open4972:0,tight671293:0,budget23481:1' .085 'blend:0' 'blend:0+POST=1' || tail -4 $D/blend.log
fi
if test -x $B/orbit; then
 python3 $D/orbit.py trace && VECLIB_MAXIMUM_THREADS=1 $PY $D/revisit.py >$D/revisit.log 2>&1 || tail -4 $D/revisit.log
fi
if test -e $D/extra.sh; then bash $D/extra.sh; fi
python3 $D/bench.py memory1 'shared32567:0,tough70891:0,spread65317:1,high611413:2' 2.11 kagu dunlin lean retrace:1 retrace:17 'retrace:53+W=1' 'retrace:6+W=2+NEXT=20' 'scent:3+SH=3' 'scent:3+SH=7+DEPTH=8+MASS=.04' 'scent:36+RANK=.35' 'scent:67+DEPTH=6' 'scent:8+BONUS=.067' scent:16 focus:1 focus:7 focus:15 'focus:19+EXTRA=.16' focus:197
python3 $D/compare.py memory1
