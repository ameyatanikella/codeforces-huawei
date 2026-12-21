set -e
D=research/experiments/oriel915
python3 "$D/groups.py" ideas
python3 "$D/bench.py" trials 'flat19413:1,traits36411:1,dag4147:0,tight59133:0,harbor50:1' 1.5 kagu kagu:r kagu@1.53158 ideas:0 ideas:1 ideas:2 ideas:4 ideas:8 ideas:16 ideas:32 ideas:63 ideas:95 ideas:128 thin lean lbe o1
python3 "$D/archives.py" trials
python3 "$D/paired.py" trials kagu,kagu:r
