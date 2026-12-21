set -e
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh gap2
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py gap2B gap2 .50 1 2 9 17 65 131
python3 "$D"/probe.py gap2M gap2 .45 1 17 131
