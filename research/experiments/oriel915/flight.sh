set -eu
D=research/experiments/oriel915
B=bin/oriel915
export SCORER=scorer_read OPENBLAS_NUM_THREADS=1 VECLIB_MAXIMUM_THREADS=1
python3 $D/wheels.py >$D/wheels.build.log 2>&1 &
a=$!
python3 $D/elements.py >$D/elements.build.log 2>&1 &
b=$!
wait $a || tail -7 $D/wheels.build.log
wait $b || tail -7 $D/elements.build.log
python3 $D/verify.py lap spin elements >$D/check5.log 2>&1 || tail $D/check5.log
FILTER=1,3,4,8,11,15,17,21,22,24 python3 $D/bench.py guard5 's1217a:0,high31579:1,traits80315:0,dag65037:1,budget23481:1,tight59133:0' .45 'lapcheck:7+TTL=64' 'spincheck:23+TTL=180' 'elementscheck:65535' 'elementscheck:43407' 'elementscheck:3964' >$D/guard5.log 2>&1
if grep ',ERR' $D/guard5.csv;then exit 1;fi
python3 $D/series.py path:54021:3 loose:37256:3 dense:80235:3 market:80758:3 simple:12661:3 drift:67186:3 >$D/series.log 2>&1
S='path54021:0,loose37256:0,dense80235:0,market80758:0,simple12661:0,drift67186:0'
python3 $D/design.py factorial1 "$S" 2.21 10 3 >$D/factorial1.log 2>&1
/Users/ameya/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/bin/python $D/effects.py factorial1 by >$D/factorial1.summary
cat $D/factorial1.summary
S='path54021:1,loose37256:1,dense80235:1,market80758:1,simple12661:1,drift67186:1'
python3 $D/bench.py turns1 "$S" 2.26 kagu dunlin surge 'spin:65+TTL=36+DAMP=1.5' 'spin:3+TTL=128+DAMP=-1' 'spin:5+TTL=380+DAMP=-1' 'spin:23+TTL=168+DAMP=-1' 'spin:17+TTL=62+DAMP=.95' 'lap:1+TTL=6' 'lap:5+TTL=54+DAMP=.84' 'lap:37+TTL=128+DAMP=1.4' 'lap:7+TTL=16+DAMP=.67+FROM=.54' >$D/turns1.log 2>&1
python3 $D/compare.py turns1
