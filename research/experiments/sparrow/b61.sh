set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/hemlock.py && bash "$D"/compile.sh hemlock; } || exit 1; { python3 "$D"/seriema.py seriema grosbeak fantail && bash "$D"/compile.sh seriema seriema_min grosbeak grosbeak_min fantail fantail_min; } || exit 1
{ python3 "$D"/check.py seriema && python3 "$D"/check.py grosbeak && python3 "$D"/check.py fantail && python3 "$D"/lexcmp.py seriema grosbeak fantail; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min seriema_min grosbeak_min fantail_min thrush_min jay_min bittern_min gull_min barbet_min munia_min manakin_min lorikeet_min jacamar_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min'
bash "$D"/beam_meter.sh > "$B"/beam_meter.log 2>&1 || { tail -16 "$B"/beam_meter.log; echo "check meter"; }
python3 "$D"/spruce.py
probe='kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min seriema_min grosbeak_min fantail_min hemlock:0 hemlock:1 hemlock:2 hemlock:3 hemlock:4 hemlock:5 hemlock:6 hemlock:7 hemlock:8 hemlock:9 hemlock:10 hemlock:11 hemlock:12 hemlock:13 hemlock:14 hemlock:15 hemlock:16 hemlock:17 hemlock:18 hemlock:19 hemlock:20 hemlock:21 hemlock:22 hemlock:23 hemlock:24 hemlock:25 hemlock:26 hemlock:27 hemlock:28 hemlock:29 hemlock:30 hemlock:31 hemlock:32'
SEED=8175214 python3 "$D"/bench.py hemlockW @"$B"/willow 1 1.87 $probe
SEED=8271281 python3 "$D"/bench.py hemlockA @"$B"/aspen 1 1.87 $probe
python3 "$D"/hemlock_results.py hemlockW hemlockA|tee "$D"/hemlockStart.txt
SEED=8524901 python3 "$D"/bench.py hemlockS @"$B"/spruce 0 1.87 $probe
SEED=8712104 python3 "$D"/bench.py hemlockB @"$B"/birch 0 1.87 $probe
python3 "$D"/hemlock_results.py hemlockW hemlockA hemlockS hemlockB|tee "$D"/hemlockFinish.txt
bash "$D"/lapidary_probe.sh > "$B"/lapidary_probe.log 2>&1 || { tail -16 "$B"/lapidary_probe.log; echo "check lapidary"; }
