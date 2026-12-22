set -e
D=research/experiments/arcflow
sed -e 's/const double factor=2.09/const double factor=atof(envs("START","2.09"))/' -e 's/const double ramp=lose/const double ramp=lose/' -e 's/rate=(accepted-last)/rate=(accepted-last)/' -e 's/target=factor\*/target=(factor+(2.09-factor)*frac)*/' -e 's/0.38:0.135/atof(envs("TEMP",".38")):0.135/' research/sources/former_names/solver_fragment.cpp > $D/freeze.cpp
clang++ -std=c++23 -march=native -O3 $D/freeze.cpp -o bin/freeze
PANEL=s03 python3 $D/matched.py frag25 plain:freeze cool:freeze,START=.88,TEMP=.14 cold:freeze,START=.34,TEMP=.09,GUIDE=1
