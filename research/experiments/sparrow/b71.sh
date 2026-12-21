set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/firecrest.py firecrest flycatcher wagtail && bash "$D"/compile.sh firecrest firecrest_min flycatcher flycatcher_min wagtail wagtail_min; } || exit 1
{ python3 "$D"/check.py firecrest && python3 "$D"/check.py flycatcher && python3 "$D"/check.py wagtail && python3 "$D"/lexcmp.py firecrest flycatcher wagtail; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min firecrest_min flycatcher_min wagtail_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='firecrest_min flycatcher_min wagtail_min kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min latch:0 latch:1 latch:2 latch:4 latch:8 latch:16 latch:32 latch:64 latch:65 latch:128 latch:129 latch:130 latch:256 latch:512 latch:1024 latch:2048 latch:2176 latch:2178 latch:4096 latch:8192 latch:16384 latch:16512 latch:24576'
SEED=2991366 python3 "$D"/bench.py latchP @"$B"/prairie 1 1.89 $study
SEED=1711121 python3 "$D"/bench.py latchM @"$B"/mesa 0 1.89 $study
python3 "$D"/latch_results.py latchP latchM|tee "$D"/latch50.txt
SEED=4674031 python3 "$D"/bench.py latchV @"$B"/vale 1 1.89 $study
SEED=8817210 python3 "$D"/bench.py latchF @"$B"/fjord 1 1.89 $study
python3 "$D"/latch_results.py latchP latchM latchV latchF|tee "$D"/latch100.txt
