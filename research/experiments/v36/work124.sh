set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
D="$(cd ../../.. && pwd)/bin/v36_study";export D
export S=../../sources/former_names/solver_v27b.cpp
python3 work124.py
cd ../../..
project=bin/v36_study/measure124
python3 research/tools/cf_gnu.py "$project"/gcc*.cpp --tag pairedWork --inputs "$project/samples" --shuffle 315937 --workers 2 --mode release
cd research/experiments/v36
python3 work124.py pairedWork
