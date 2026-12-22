set -eu
source low_power_check.sh
bash onsetstats.sh >onsetstats.log 2>&1
bash build.sh annulus annulcheck
g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/v36b.cpp -o "$D/v36b"
export WORKERS=${WORKERS:-4}
python3 benchb.py anncheck .213 trial1 v36b adjusted counter annulcheck:ITEMS=1:CHARGE=13:DEPTH=3:INTERVAL=4096 annulcheck:ITEMS=5:DEPTH=92:INTERVAL=8192
python3 meters.py anncheck RING
python3 verifyruns.py anncheck
python3 benchb.py anncycle1 1.853 harbor2,hollow2,study3,willow1 v36b adjusted counter annulus:CHARGE=0 annulus annulus:CHARGE=.64 annulus:CHARGE=2.8:DEPTH=48 annulus:CHARGE=1.12:DEPTH=3:INTERVAL=8192 annulus:ITEMS=1:CHARGE=1.1:DEPTH=24 annulus:ITEMS=2:CHARGE=1.1:DEPTH=24 annulus:ITEMS=3:CHARGE=1.5 annulus:ITEMS=4:CHARGE=1.5 annulus:ITEMS=5:CHARGE=1.9:DEPTH=32 annulus:ITEMS=6:CHARGE=7:DEPTH=5 annulus:BORN=.6:DIES=.97:DEPTH=8:CHARGE=2.3
python3 stats.py anncycle1.csv
python3 compact36.py anncycle1
python3 rates2.py anncycle1
python3 meters.py anncycle1 RING
