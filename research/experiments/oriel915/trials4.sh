set -eu
D=research/experiments/oriel915
B=bin/oriel915
EXTRA="${1-}"
if test -x "$B/localprod/surge";then
 python3 $D/checkelapsed.py surge >$D/cpu-surge.log 2>&1 || tail $D/cpu-surge.log
fi
VECLIB_MAXIMUM_THREADS=1 OPENBLAS_NUM_THREADS=1 /Users/ameya/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/bin/python $D/odds.py >$D/odds.log 2>&1 || tail -7 $D/odds.log
if test -z "$EXTRA"; then
 python3 $D/macro.py >$D/macro.build.log 2>&1
 if python3 $D/verify.py macro >$D/check4.log 2>&1;then
  FILTER=1,3,4,8,11,15,17,21,22,24 python3 $D/bench.py guard4 's1217a:0,high31579:1,traits80315:0,dag65037:1,budget23481:1,tight59133:0' .54 'macrocheck:3+HZ=154+GAP=3+LEN=3+FROM=.12' 'macrocheck:1+LEN=4+HZ=146+GAP=2+FROM=.22' >$D/guard4.log 2>&1
  if ! grep ',ERR' $D/guard4.csv;then EXTRA='macro:1+HZ=38+GAP=1 macro:3+HZ=68+GAP=0+LEN=3 macro:3+HZ=15+GAP=3+LEN=5';fi
 else tail $D/check4.log;fi
fi
SUITE='links36301:2,spread65317:0,thin37282:1,high611413:0,spread90531:1'
python3 $D/bench.py routes1 "$SUITE" 2.17 kagu dunlin lean 'front:9+LEN=116+PORT=.42' 'front:2+LEN=96+HEAT=1.5+PORT=.30+FROM=.62' 'front:26+LEN=174+HEAT=1.18+COLD=.88+PORT=.35' 'front:9+LEN=78+HEAT=1.65+PORT=.54+FROM=.67+SPAN=.008' 'replicas:1+DUTY=1+TOTAL=4+MULT=.84' 'replicas:3+FROM=.59+STEPS=1+LOSS=4+MULT=.91' 'replicas:3+FROM=.66+STEPS=3+MULT=1.22+LOSS=6' $EXTRA
python3 $D/compare.py routes1
