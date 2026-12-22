set -eu
name=$1
folder=research/experiments/$name
python3 "$folder/build.py"
python3 research/experiments/tidepool/pack.py research/sources/former_names/solver_$name.cpp versions/compact/$name.cpp
g++-16 -O3 -march=native -std=c++23 versions/compact/$name.cpp -o bin/$name/$name
python3 research/experiments/catamaran/run.py "$name" "$2" > "$folder/s$2.csv"
python3 research/experiments/catamaran/report.py "$folder/s$2.csv"
