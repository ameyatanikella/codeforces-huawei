set -eu
bash build.sh volume
g++ -O3 -march=native -std=c++20 -DSOLVER="\"$D/volume.cpp\"" checkvolume.cpp -o "$D/checkvolume"
"$D/checkvolume"
WORKERS=6 python3 benchb.py volumes1 1.817 study1,trial2,harbor0 adjusted stages volume volume:BEND=2.5:VOL=.43:FAIR=.82 volume:BEND=4.2:VOL=1:FAIR=.55 volume:BEND=5.3:VOL=.7:FAIR=1.2 volume:BEND=3.8:VOL=.22:FAIR=2.2:PASSES=0 volume:BEND=3.1:VOL=.12:FAIR=1.34 volume:BEND=3.9:VOL=1:FAIR=.19
python3 stats.py volumes1.csv
python3 totals.py volumes1
SHORT=1 python3 strata.py volumes1 volume
