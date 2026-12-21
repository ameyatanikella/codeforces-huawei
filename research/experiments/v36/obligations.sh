set -eu
bash build.sh obligations
export WORKERS=6
python3 viewrun.py obligation1 ledger .317 post36base preferences obligations obligations:LEVEL=-.12:ARC=.12:MOVE=.5:FINE=.34:FEE=.08 obligations:FLAGS=1:LEVEL=.17:ARC=.14:FINE=.29 obligations:FLAGS=2:LEVEL=.08:ARC=.19:FINE=.45 obligations:FLAGS=7:LEVEL=.25:ARC=.077:FINE=.17 obligations:FLAGS=11:ARC=.058:LEVEL=.047:FEE=.135 obligations:FLAGS=19:LEVEL=-.02:ARC=.078:MOVE=.6 obligations:MAXD=1:LEVEL=.36:ARC=.056:MOVE=.2 obligations:FLAGS=23:LEVEL=.17:ARC=.047:MOVE=.2:MAXD=2
test "$(wc -l < obligation1.csv)" -eq 968
