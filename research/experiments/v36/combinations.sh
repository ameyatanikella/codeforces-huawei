set -eu
bash build.sh combinations
WORKERS=6 python3 replay.py ranks1 ledger .25 trellis:ROWS=1680 combinations:ROWS=1680:ADD=0 combinations:ROWS=760:ADD=0 combinations:ROWS=760:HOW=0 combinations:ROWS=760:HOW=1 combinations:ROWS=760:HOW=2 combinations:ROWS=760:HOW=3 combinations:ROWS=760:HOW=4 combinations:ROWS=760:HOW=6 combinations:ROWS=1680:HOW=-1:ADD=1900 combinations:ROWS=1680:HOW=-1:REF=1:ADD=1800 combinations:ROWS=1680:HOW=-1:LAG=23:ADD=1900
