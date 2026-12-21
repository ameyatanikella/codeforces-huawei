set -eu
bash build.sh preferences discrepancy
export WORKERS=6
python3 viewrun.py premise1 ledger .318 post36base preferences preferences:WIDTH=365:FEE=.142 preferences:WIDTH=152:SPAN=93 discrepancy discrepancy:DISC=1:RANK=.063:MEM=.95 discrepancy:DISC=2:RANK=.118 discrepancy:DISC=0:RANK=-.072:MEM=.94 discrepancy:DISC=1:RANK=-.09:MEM=.57 discrepancy:DISC=2:RANK=.38:MEM=.53:SLACK=.054 discrepancy:DISC=3:RANK=.141:MEM=.79 discrepancy:DISC=2:RANK=.16:MEM=.98:WIDTH=387
test "$(wc -l < premise1.csv)" -eq 1056
