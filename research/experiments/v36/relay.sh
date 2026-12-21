set -eu
bash build.sh relay
export WORKERS=6
python3 viewrun.py relay1 ledger .341 post36base views:VIEWS=0:POPULAR=.053:SLOTS=.037 relay relay:ALT=2:LIFE=11 relay:ALT=2:LIFE=19:TABLE=65536 relay:ALT=2:LIFE=2:WIDTH=142 relay:LIFE=14:WIDTH=165:MODE=2 relay:LIFE=40:WIDTH=181 relay:LIFE=6:FORGET=1:TABLE=16384 relay:LIFE=5:WIDTH=431:ALT=2:TABLE=4096 relay:LIFE=1:ALT=1:TABLE=8192 relay:LIFE=16:ALT=2:MONEY=.72
test "$(wc -l < relay1.csv)" -eq 1056
