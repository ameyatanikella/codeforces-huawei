set -eu
bash build.sh sprout
g++ -O2 -std=c++20 -DSOLVER="\"$D/sprout.cpp\"" -DTESTING36 checksprout.cpp -o "$D/checksprout"
"$D/checksprout"
export WORKERS=6
python3 viewrun.py grow1 ledger .319 post36base post36base:SCATTER=0:SPAN=53 sprout sprout:PLAN=1:SPAN=51:SCATTER=.1 sprout:PLAN=2:SCATTER=0:SPAN=61 sprout:PLAN=3:SCATTER=.51:CHUNK=7 sprout:PLAN=0:CHUNK=1:WIDTH=478:MISSING=.08:FEE=.105 sprout:PLAN=4:CHUNK=5:WIDTH=659:FEE=.088 sprout:PLAN=1:WIDTH=124:MISSING=.051:FEE=.093:SPAN=39 sprout:PLAN=2:CHUNK=1:WIDTH=100:MISSING=-.022:FEE=.12:SPAN=55 sprout:CHUNK=1:WIDTH=432:SWEEP=1:FEE=.042:DEG=5:SCATTER=0 sprout:WIDTH=89:SPAN=31:FEE=.163:COST=.64:MISSING=.11
test "$(wc -l < grow1.csv)" -eq 1056
