set -eu
bash build.sh diverse
export WORKERS=6
python3 viewrun.py spread1 ledger .305 views:VIEWS=0:POPULAR=0:SOURCE=0 views:VIEWS=0:POPULAR=.053:SLOTS=.037 diverse:WD=0 diverse diverse:DIFFER=2:WD=.035 diverse:DIFFER=3:WD=.044 diverse:DIFFER=4:WD=.11 diverse:DIFFER=5:WD=.082 diverse:DIFFER=6:WD=.14 diverse:DIFFER=7:WD=.105 diverse:DIFFER=1:WD=.021:GROW=.53:WIDTH=187 diverse:DIFFER=1:WD=.093:SLOTS=0:POPULAR=0
