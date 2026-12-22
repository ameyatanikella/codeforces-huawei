set -e
D=research/experiments/arcflow
python3 $D/plug.py
clang++ -march=native -O3 -std=c++23 research/sources/former_names/solver_arcflow.cpp -o bin/arcflow
python3 $D/matched.py wideFlow seed:arcflow,GUIDE=1 rank:arcflow,GUIDE=2 both:arcflow heavy:arcflow,AMP=1.7
