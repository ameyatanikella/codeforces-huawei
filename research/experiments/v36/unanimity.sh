set -eu
bash build.sh unanimity
export WORKERS=6
python3 viewrun.py agree1 ledger .294 views:VIEWS=0:POPULAR=.053:SLOTS=.037 unanimity:AGREE=0 unanimity unanimity:AGREE=6:EXEMPT=4:ENDS=0 unanimity:AGREE=20:EXEMPT=1:ENDS=0:WIDTH=210 unanimity:AGREE=24:EXEMPT=0:BORN=.12 unanimity:AGREE=5:EXEMPT=1:WIDTH=550:WIDE=2 unanimity:AGREE=16:EXEMPT=1:ENDS=1:WIDE=2 unanimity:AGREE=7:EXEMPT=9:WIDTH=204 unanimity:AGREE=3:EXEMPT=0:WIDE=0 unanimity:AGREE=9:EXEMPT=3:BORN=.42:WIDTH=191 unanimity:AGREE=9:EXEMPT=4:LAST=.55:WIDTH=191
test "$(wc -l < agree1.csv)" -eq 1056
