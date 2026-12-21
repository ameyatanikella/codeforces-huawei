set -eu
export WORKERS=6
python3 viewrun.py labels2 ledger .314 post36base preferences preferences:CAP=8:SPAN=156:DEG=23 learned:CAP=8:DEG=21:SPAN=152 learned:BROAD=1 learned:BROAD=3:CAP=8:SPAN=147 learned:BROAD=7:CAP=7:DEG=11 learned:BROAD=8:CAP=7:DEG=12 learned:BROAD=1:PRE=3:ROLL=.27:SIZE=7 learned:BROAD=3:CAP=8:SPAN=156:DEG=18:WIDTH=143 learned:BROAD=1:CAP=8:SPAN=168:DEG=23:WIDTH=156:ADJ=.12:FEE=.16 learned:BROAD=3:EDGES=0:ADJ=0:STEP=0:WEIGHTH=1:WEIGHTS=1
test "$(wc -l < labels2.csv)" -eq 1056
