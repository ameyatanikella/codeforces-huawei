set -eu
bash build.sh backprice
export WORKERS=6
python3 viewrun.py direction1 ledger .307 post36base preferences learned backprice backprice:BAND=15:FD=0:FUTURE=.33 backprice:BAND=110:FD=.77:FUTURE=.62:FC=.57 backprice:FUTURE=.75:FD=.2:FA=.8:FS=.73:OPENED=1 backprice:AVAIL=1:BAND=19:EDGES=.11:ADJ=0:STEP=.21 backprice:AVAIL=0:OPTIONS=1:BAND=25:FD=.38 backprice:FUTURE=.59:WIDTH=486:BAND=65 backprice:FC=0:FD=.64:BAND=45:ADJ=0:FUTURE=.66:FA=.18:FS=.18
test "$(wc -l < direction1.csv)" -eq 968
