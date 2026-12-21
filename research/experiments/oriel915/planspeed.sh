set -eu
D=research/experiments/oriel915
B=bin/oriel915
python3 $D/swift.py swift flex >$D/swift.build.log 2>&1 & a=$!
python3 $D/trajectory.py >$D/trajectory.build.log 2>&1 & b=$!
python3 $D/renew.py >$D/renew.build.log 2>&1 & c=$!
python3 $D/outcome.py >$D/outcome.build.log 2>&1 & id=$!
wait $a || tail -6 $D/swift.build.log
wait $b || tail -6 $D/trajectory.build.log
wait $c || tail -6 $D/renew.build.log
wait $id || tail -6 $D/outcome.build.log
if test -x $B/trajectory; then
 FILTER=1,3,5,7,10,12,14,15,19,23 python3 $D/bench.py phases 'flat19413:1,traits80315:2,s1217a:3,loose41137:0,dag2573:1,tight671293:0' 2.4 trajectory
 python3 $D/readtrack.py phases >$D/track.txt
fi
if test -x $B/outcome; then python3 $D/observe.py >$D/observe.log 2>&1 || tail -8 $D/observe.log;fi
if test -s $D/observe.log;then
 VECLIB_MAXIMUM_THREADS=1 /Users/ameya/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/bin/python $D/learn.py >$D/learn.log 2>&1 || tail -5 $D/learn.log
fi
python3 $D/bench.py speed1 'dag65037:2,flat64031:1,loose41137:2,traits36411:0' 1.96 kagu dunlin lean swift flex renew:1 'renew:2+JUMP=.12' 'renew:7+JUMP=.14' 'renew:19+JUMP=.18+FROM=.32' 'renew:0+WARP=.72' 'renew:0+WARP=1.37'
python3 $D/compare.py speed1
