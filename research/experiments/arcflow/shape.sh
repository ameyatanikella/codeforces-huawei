set -e
D=research/experiments/arcflow
python3 $D/shape.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_flowprior.cpp -o bin/flowprior
python3 $D/matched.py priorWide boost:flowprior strong:flowprior,MAG=.58,LAST=.7 novel:flowprior,MAG=-.18,GUIDE=1 coarse:flowprior,OUTER=1,MAG=.24,GUIDE=1
