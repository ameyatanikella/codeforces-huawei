set -eu
D=research/experiments/oriel915
B=bin/oriel915
python3 $D/macro.py >$D/macro.build.log 2>&1 &
a=$!
python3 $D/returning.py >$D/returning.build.log 2>&1 &
b=$!
if python3 $D/accelerate.py >$D/accelerate.log 2>&1;then export SCORER=scorer_read;cat $D/accelerate.log;else tail $D/accelerate.log;fi
EXTRA=''
if wait $a;then
 if python3 $D/verify.py macro >$D/check4.log 2>&1;then
  FILTER=1,3,4,8,11,15,17,21,22,24 python3 $D/bench.py guard4 's1217a:0,high31579:1,traits80315:0,dag65037:1,budget23481:1,tight59133:0' .54 'macrocheck:3+HZ=154+GAP=3+LEN=3+FROM=.12' 'macrocheck:1+LEN=4+HZ=146+GAP=2+FROM=.22' >$D/guard4.log 2>&1
  if ! grep ',ERR' $D/guard4.csv;then EXTRA='macro:1+HZ=38+GAP=1 macro:3+HZ=68+GAP=0+LEN=3 macro:3+HZ=15+GAP=3+LEN=5';fi
 else tail $D/check4.log;fi
else tail $D/macro.build.log;fi
python3 $D/reserve.py mix:807531 stress:291635 >$D/sets1.log 2>&1 || tail -10 $D/sets1.log
export OPENBLAS_NUM_THREADS=1 VECLIB_MAXIMUM_THREADS=1
/Users/ameya/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/bin/python $D/history.py >$D/history.log 2>&1 || tail -8 $D/history.log
if wait $b;then
 FILTER=2,5,7,10,13,15,17,20,21,23 python3 $D/bench.py recur 's1217a:2,tight59133:0,dag65037:0,high31579:0,traits80315:0,flat64031:0' 2.26 'returning:64'
 python3 $D/recency.py recur 'returning:64' >$D/recur.log
 cat $D/recur.log
else tail $D/returning.build.log;fi
bash $D/full1.sh >$D/full1.log 2>&1 || tail -12 $D/full1.log
bash $D/trials4.sh "$EXTRA" >$D/routes1.log 2>&1
