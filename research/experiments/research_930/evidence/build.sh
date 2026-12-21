#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p run
c++ -std=c++17 -O2 reference/local_scorer.cpp -o reference/local_scorer
c++ -std=c++17 -O2 experiments/probe.cpp -o run/probe
c++ -std=c++17 -O2 experiments/subset_probe.cpp -o run/subset_probe
c++ -std=c++17 -O2 experiments/targeted_probe.cpp -o run/targeted_probe
c++ -std=c++17 -O1 -g -fsanitize=address,undefined experiments/verify_subset.cpp -o run/verify_subset
./run/verify_subset
