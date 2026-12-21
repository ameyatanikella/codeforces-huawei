set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/talus.py
bash "$D"/compile.sh talus
refs="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min"
SEED=9149677 PANEL=1,2,3,5,6,8,9,11,14,15,16,18,19,20,22,23,25 python3 "$D"/bench.py talusCheck @"$B"/broad 1 .82 $refs talus:16384 talus:16385 talus:16386 talus:16446 talus:16925 talus:16542 talus:16670
python3 "$D"/talus_results.py talusCheck
