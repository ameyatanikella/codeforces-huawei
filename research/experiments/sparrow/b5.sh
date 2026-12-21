set -e
D=research/experiments/sparrow
B=bin/sparrow
python3 $D/chronicle.py
bash $D/compile.sh chronicle
arms='spinnaker spinnaker:r v38_original v38_original:r v36d chronicle:1 chronicle:5 chronicle:11 chronicle:16 chronicle:32 chronicle:64 chronicle:17 chronicle:33'
python3 $D/bench.py chrB @$B/broad 01 2 $arms
python3 $D/bench.py chrM crestR3_100 01 2 $arms
