set -eu
D=research/experiments/oriel915
B=bin/oriel915
for a in steady surge front replicas meet;do
 python3 $D/$a.py >$D/$a.build.log 2>&1 &
done
wait
for a in steady surge front replicas;do
 if ! test -x $B/$a;then head $D/$a.build.log;exit 3;fi
done
python3 $D/verify.py steady surge front replicas >$D/check3.log 2>&1
FILTER=1,4,5,8,13,16,19,22,25 python3 $D/bench.py guard3 's1217a:2,flat19413:1,tight59133:0,dag65037:1,budget23481:1' .55 steadycheck surgecheck 'frontcheck:10+PORT=.78+LEN=86+FROM=.08' 'frontcheck:33+PORT=.73+HEAT=1.6+FROM=.22' 'replicascheck:3+FROM=.12+STEPS=1' 'replicascheck:1+MULT=1.25+FROM=.16+STEPS=1'
if grep ',ERR' $D/guard3.csv;then exit 4;fi
if test -x "$B/meet";then
 python3 $D/replay.py meet1 'dag65037:0,traits80315:0,flat64031:0,open4972:0,tight671293:0,budget23481:1' .22 'be:0' 'meet:1' 'meet:1+FILL=1+W=220+STRIDE=4' 'meet:1+FILL=4+W=108+STRIDE=9' 'meet:1+FILL=2+W=180+STRIDE=5+POST=1' 'meet:0' || echo "Check join log"
fi
SUITE='links36301:0,wide38681:1,spread65317:2,shared32567:1,thin37282:0,tough70891:2'
python3 $D/bench.py hold3 "$SUITE" 2.55 kagu dunlin kagu:r dunlin:r 'scent:36+RANK=.35' 'focus:19+EXTRA=.16' steady surge
python3 $D/reliability.py hold3 'scent:36+RANK=.35' 'focus:19+EXTRA=.16' steady surge
