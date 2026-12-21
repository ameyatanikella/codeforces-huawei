set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/woodstar.py woodstar triller broadbill && bash "$D"/compile.sh woodstar woodstar_min triller triller_min broadbill broadbill_min; } || exit 1
{ python3 "$D"/check.py woodstar && python3 "$D"/check.py triller && python3 "$D"/check.py broadbill && python3 "$D"/lexcmp.py woodstar triller broadbill; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min woodstar_min triller_min broadbill_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='woodstar_min triller_min broadbill_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min confluence:0 confluence:1 confluence:2 confluence:3 confluence:4 confluence:5 confluence:6 confluence:7 confluence:8 confluence:9 confluence:10 confluence:11 confluence:17 confluence:19 confluence:33 confluence:65 confluence:73 confluence:129 confluence:139 confluence:258 confluence:266'
SEED=3195831 python3 "$D"/bench.py confluenceA @"$B"/aspen 2 1.88 $study
SEED=4718183 python3 "$D"/bench.py confluenceW @"$B"/willow 1 1.88 $study
python3 "$D"/confluence_results.py confluenceA confluenceW|tee "$D"/confluence50.txt
SEED=8340693 python3 "$D"/bench.py confluenceP @"$B"/prairie 0 1.88 $study
SEED=5520017 python3 "$D"/bench.py confluenceF @"$B"/fjord 1 1.88 $study
python3 "$D"/confluence_results.py confluenceA confluenceW confluenceP confluenceF|tee "$D"/confluence100.txt
