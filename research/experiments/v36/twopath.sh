set -eu
bash build.sh twopath
g++ -O2 -std=c++20 -I. -DTESTING36 -DSOLVER="\"$D/twopath.cpp\"" checktwo.cpp -o "$D/checktwo"
"$D/checktwo"
bash audit36.sh twopath
WORKERS=6 python3 benchb.py paths1 1.84 study1,probe0,coast0 stages adjusted twopath twopath:NEAR=0:EACH=2048 twopath:NEAR=2:EACH=2048:PULL=2 twopath:NEAR=3:LEN=6:EACH=2048:OLD=4096 twopath:NEAR=4:LEN=4:EACH=1024:TWO=.8 twopath:TWO=0:EACH=2048:START=.49:NEAR=1 twopath:EACH=1024:LEN=4:NEAR=1:PULL=5:START=.52
python3 meters.py paths1 PAIR
python3 stats.py paths1.csv
SHORT=1 python3 strata.py paths1 twopath
python3 totals.py paths1
