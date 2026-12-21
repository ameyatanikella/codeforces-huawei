set -eu
bash build.sh defer
python3 replay.py delay1 ledger .2 defer:ROWS=192 defer:ROWS=512:KW=6 defer:ROWS=800:KW=4 defer:ROWS=280:KW=18 defer:ROWS=1100:KW=12 defer:ROWS=650:KW=16:DIR=0 defer:ROWS=650:KW=16:DIR=1 defer:ROWS=1160:KW=4:EXT=.55
