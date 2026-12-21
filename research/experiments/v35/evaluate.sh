#!/bin/bash
set -eu
export WORKERS=8
python3 bench.py standard full shh v35
python3 stats.py standard.csv -d
python3 bench.py confirm 2 val0,val1,val2,val3 v35
python3 stats.py confirm.csv -d
python3 bench.py stress 2 world3501/ind,world3501/risk,world3501/block,world3501/tight,world3501/mix v35
python3 bench.py controlled 2 axes3501/budget,axes3501/gain,axes3501/ties,axes3501/hazard,axes3501/roles v35
python3 stats.py stress.csv controlled.csv -d
