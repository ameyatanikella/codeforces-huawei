set -e
python3 research/experiments/summit/lab.py "$@"
clang++ -std=c++23 -O3 -march=native bin/stride/"$1".cpp -o bin/stride/"$1"
