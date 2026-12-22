set -eu
D=research/experiments/oriel915
B=bin/oriel915
if python3 $D/full.py surge >$D/full1.compile.log 2>&1; then
 tail -5 $D/full1.compile.log
 if test -f $B/mix807531/manifest.json && test -f $B/stress291635/manifest.json;then
  EXECDIR=$B/localprod SCORER=scorer python3 $D/bench.py full1 'mix807531:01,stress291635:01' default kagu dunlin surge
  python3 $D/reliability.py full1 surge
 fi
else tail -12 $D/full1.compile.log;fi
