set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-4} CLOCKED=1
python3 $D/polarbench.py run polar23 traits36411:1,spread65317:1,tight59133:0,dag2573:2 2.0 5287201
python3 $D/polarbench.py polar23 > $D/polar23.txt
