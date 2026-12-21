#!/bin/bash
set -eu
while [ ! -s s13.csv ] || [ $(wc -l <s13.csv) -lt 211 ];do sleep 1;done
python3 dev.py >dev.log
python3 screen.py s{1..13}.csv >development.log
bash final.sh >final.log 2>&1
bash mechanism.sh >mechanism.log 2>&1
