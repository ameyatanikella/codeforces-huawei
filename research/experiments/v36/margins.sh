set -eu
bash margins_test.sh
if grep -q "return" mcheck.csv;then exit 4;fi
test "$(wc -l < mcheck.csv)" -ge 14
export WORKERS=6
python3 viewrun.py tail1 ledger .32 views:VIEWS=0:POPULAR=.053:SLOTS=.037 margins:POPULAR=0:SLOTS=0:EXT=0 margins:POPULAR=0:SLOTS=0 margins:EXT=0 margins margins:TEMP=.092:WIDTH=203:POPULAR=.11:SLOTS=.18 margins:TEMP=.31:WIDTH=280:SLOTS=.43:POPULAR=.06 margins:TEMP=.55:POPULAR=-.06:SLOTS=.17 margins:TEMP=.22:POPULAR=.122:SLOTS=-.029 margins:EXT=0:TEMP=.4:WIDTH=176:POPULAR=.083:SLOTS=.102
test "$(wc -l < tail1.csv)" -eq 880
