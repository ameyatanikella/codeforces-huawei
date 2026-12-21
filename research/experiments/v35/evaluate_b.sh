#!/bin/bash
set -euo pipefail
export WORKERS=8
python3 bench.py standard_b full shh v35b
python3 stats.py standard_b.csv -d
python3 bench.py confirm_b 2 new0,new1,new2,new3 v35b
python3 stats.py confirm_b.csv -d
python3 bench.py stress_b 2 world3501/ind,world3501/risk,world3501/block,world3501/tight,world3501/mix v35b
python3 bench.py controlled_b 2 axes3501/budget,axes3501/gain,axes3501/ties,axes3501/hazard,axes3501/roles v35b
python3 stats.py standard_b.csv confirm_b.csv stress_b.csv controlled_b.csv -d | tee results_b.log
python3 results_b.py standard_b confirm_b stress_b controlled_b | tee rescore_b.log
