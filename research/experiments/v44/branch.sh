#!/bin/bash
set -eu
D=research/experiments/v44
B=bin/v44_study
python3 "$D"/branch.py
bash "$D"/compile.sh counter branch
