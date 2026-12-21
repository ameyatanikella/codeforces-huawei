set -e
D=research/experiments/sparrow
B=bin/sparrow
python3 $D/ship.py jackdaw
python3 $D/shelf.py
bash $D/compile.sh jackdaw jackdaw_min shelf relax tally
python3 $D/check.py jackdaw
python3 $D/test_debt.py
PANEL=1,2,3,5,6,9,10,12,15,18,19,20,22,23,24 python3 $D/bench.py tallyA @$B/broad 0 1.4 tally
python3 $D/mix.py 729845 4 mixed
arms='spinnaker spinnaker:r v38_original v38_original:r v36d jackdaw_min chronicle:1 sparrow_min shelf:37 shelf:69 shelf:133 shelf:261 shelf:533 shelf:2069 shelf:16421 shelf:65573'
python3 $D/bench.py mix1 @$B/mixed 012 2 $arms
PANEL=6,7,8,9,10,11,12,13,14,15,16,17,18,21,23,24,25 python3 $D/bench.py debtB @$B/broad 012 2 spinnaker spinnaker:r v38_original v38_original:r v36d relax:0 relax:1 relax:5 relax:17 relax:32 relax:37 relax:48
