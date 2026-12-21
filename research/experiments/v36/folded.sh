set -eu
bash build.sh folded
export WORKERS=6
python3 viewrun.py fold1 ledger .19 views:VIEWS=0:POPULAR=.053:SLOTS=.037 folded folded:PART=160:ALIGN=0 folded:PART=45:ALIGN=0 folded:PART=25:ALIGN=0 folded:PART=25 folded:PART=180 folded:PART=93:SPREAD=2:KEEP=.08 folded:PART=92:SPREAD=2:ALIGN=64:SIZES=960 folded:PART=64:SPREAD=1:ALIGN=1:SIZES=2040 folded:PART=55:SPREAD=2:SIZES=500:BORN=.39 folded:PART=0:ROUNDS=1:SIZES=1900
test "$(wc -l < fold1.csv)" -eq 1056
