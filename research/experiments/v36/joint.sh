set -eu
bash build.sh joint
g++ -O3 -march=native -std=c++20 -DSOLVER="\"$D/joint.cpp\"" checkjoint.cpp -o "$D/checkjoint"
"$D/checkjoint"
export WORKERS=6
python3 viewrun.py unions1 ledger .312 post36base preferences joint joint:START=.56 joint:ORDER=1 joint:ORDER=2 joint:SPAN=70 joint:SPAN=132:START=.35 joint:SPAN=132:ORDER=1 joint:SPAN=175:ORDER=2:START=.32 joint:SPAN=245:PICK=2 joint:SPAN=195:PICK=1
test "$(wc -l < unions1.csv)" -eq 1056
