#!/bin/bash
set -eu
python3 results.py standard confirm stress controlled | tee rescore.log
python3 stats.py standard.csv confirm.csv stress.csv controlled.csv -d | tee results.log
python3 gen.py new 352983123 4
