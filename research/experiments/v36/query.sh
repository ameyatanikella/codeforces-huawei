set -eu
bash build.sh counter query
g++ -O3 -march=native -std=c++20 -DSOLVER="\"$D/query.cpp\"" checkquery.cpp -o "$D/checkquery"
"$D/checkquery"
WORKERS=6 python3 benchb.py thermalunion1 1.855 willow2,study3,delta2 adjusted counter query query:FACTORQ=0:DEBT=0 query:FACTORQ=.36:DEBT=.6:BEGINQ=.63:PARTQ=.07 query:FACTORQ=1:DEBT=3:SPAN=105:PARTQ=.085 query:SPAN=174:FACTORQ=.47:BEGINQ=.46:PARTQ=.12 query:SPAN=80:FACTORQ=0:DEBT=0:BEGINQ=.65:PARTQ=.06 query:SPAN=215:FACTORQ=.85:PICK=1:DEBT=1.5 query:FACTORQ=.6:PICK=2:PARTQ=.095
python3 stats.py thermalunion1.csv
python3 compact36.py thermalunion1
python3 rates2.py thermalunion1
python3 meters.py thermalunion1 JOINT
SHORT=1 python3 strata.py thermalunion1 query
