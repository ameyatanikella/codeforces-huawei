set -eu
bash build.sh learned
export WORKERS=6
python3 viewrun.py labels1 ledger .325 post36base preferences preferences:FEE=.24:POPULAR=.036:SLOTS=.094 learned learned:FEE=.24:EDGES=.36:STEP=0:WEIGHTS=1.74:ADJ=.21 learned:EDGES=0:STEP=-.17:BILL=.8:ADJ=.29:FEE=.31 learned:PRE=15:ROLL=.66:CLOCKP=.09:FEE=.14:ADJ=.12 learned:PRE=3:ROLL=.36:FEE=.21:ADJ=.12 learned:PRE=7:ROLL=.5:FEE=.16 learned:PRE=16:ROLL=.55:FEE=.15 learned:PRE=15:ROLL=.89:EDGES=.21:STEP=.22:ADJ=.05:FEE=.096:CLOCKP=.16 learned:EDGES=.17:PRE=6:ROLL=.27:ADJ=.05:FEE=.19:BROAD=1
test "$(wc -l < labels1.csv)" -eq 1056
