#!/bin/bash
set -euo pipefail
# Regression tests of full entrypoint, as well as the independent move audit.
name=${1:-readable}
g++ -O2 -std=c++20 -g -Wall -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all "$D/$name.cpp" -o "$D/sanitize"
g++ -O2 -std=c++20 -g -Wall -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all -DMOCK_WIN "$D/$name.cpp" -o "$D/sanitize.mock"
python3 smoke36.py "$name" sanitize sanitize.mock
