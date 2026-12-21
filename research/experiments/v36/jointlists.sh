set -eu
bash build.sh jointlists
python3 builder.py checklists
g++ -O3 -march=native -std=c++20 -I. "$D/checklists.cpp" -o "$D/checklists"
python3 listreport.py
WORKERS=6 python3 benchb.py equity1 1.893 raven0,kelp1,coast3 adjusted counter jointlists jointlists:DUPE=-1.2 jointlists:DUPE=.36:SWEEPS=1 jointlists:DUPE=1.6 jointlists:DUPE=3.2:SWEEPS=3 jointlists:DUPE=1:SHARED=0:SWEEPS=1 jointlists:DUPE=1:SHARED=2:SWEEPS=1 jointlists:DUPE=-.52:SHARED=0
python3 stats.py equity1.csv
python3 compact36.py equity1
python3 rates2.py equity1
python3 meters.py equity1 ASSIGN
