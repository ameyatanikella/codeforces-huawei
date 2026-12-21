set -eu
bash build.sh tide
g++ -O3 -march=native -std=c++20 -DSOLVER="\"$D/tide.cpp\"" checktide.cpp -o "$D/checktide"
"$D/checktide"
WORKERS=6 python3 benchb.py tide1 1.814 wave1,coast0,trial0 adjusted stages tide tide:LOSS=0:DIV=0:MOOD=0 tide:OPEN=.49:END=.97:SPEND=.08:MOOD=1.61:WIDTH=76 tide:WIDTH=28:SPAN=56:SPEND=.12:DEG=8 tide:WIDTH=128:SPAN=96:SPEND=.16:LOSS=.43 tide:SPEND=.095:LOSS=2.6:MOOD=2.2:DIV=.02:OPEN=.36 tide:ISLANDS=0:SPAN=88:DIV=.01:LOSS=.32 tide:OPEN=.65:END=.978:SPEND=.094:WIDTH=152:LOSS=.76:MOOD=.78
python3 stats.py tide1.csv
python3 rates2.py tide1
python3 meters.py tide1 TIDE
SHORT=1 python3 strata.py tide1 tide
