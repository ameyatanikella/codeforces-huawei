set -e
D=research/experiments/sparrow
B=bin/sparrow
python3 $D/isolate.py
bash $D/compile.sh isolate
arms='spinnaker v38_original v38_original:r v36d isolate:1 isolate:2 isolate:3 isolate:4 isolate:5 isolate:6 isolate:7 isolate:8 isolate:9'
python3 $D/bench.py isoB @$B/broad 01 2.0 $arms
python3 $D/bench.py isoM crestR3_100 01 2.0 $arms
