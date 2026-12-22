set -eu
D=research/experiments/oriel915
B=bin/oriel915
export SCORER=scorer_read
python3 $D/rake.py >$D/rake.build.log 2>&1 &
a=$!
python3 $D/anchor.py >$D/anchor.build.log 2>&1 &
b=$!
python3 $D/climate.py >$D/climate.build.log 2>&1 &
c=$!
python3 $D/elastic.py >$D/elastic.build.log 2>&1 &
d=$!
wait $a || tail $D/rake.build.log
wait $b || tail $D/anchor.build.log
wait $c || tail $D/climate.build.log
wait $d || tail $D/elastic.build.log
python3 $D/verify.py rake anchor climate elastic >$D/verify6.log 2>&1 || tail $D/verify6.log
FILTER=1,3,4,6,7,12,14,17,18,20,23,25 python3 $D/bench.py guard6 'mix807531:2,stress291635:3,tight59133:1,dag65037:0' .445 'rakecheck:31+WAYS=5' 'anchorcheck:255+WAYS=5' 'climatecheck:127' 'elasticcheck:14+CAP=2+REACH=16+INTERVAL=8192' 'elasticcheck:1+CAP=24+REACH=24' 'elasticcheck:5+CAP=1+REACH=3'
if grep ',ERR' $D/guard6.csv;then exit 1;fi
