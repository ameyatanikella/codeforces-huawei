set -eu
# Run the lightweight motion diagnostic ahead of this timed batch if its capture is present.
if test -d "$D/drift1";then bash tempdiag.sh;fi
bash build.sh meetrows
g++ -O3 -march=native -std=c++20 -DSOLVER="\"$D/meetrows.cpp\"" checkrows.cpp -o "$D/checkrows"
"$D/checkrows"
export WORKERS=6
python3 viewrun.py unions2 ledger .322 post36base preferences joint meetrows meetrows:QUEUES=6 meetrows:QUEUES=44 meetrows:START=.51:QUEUES=46 meetrows:SPAN=103:QUEUES=16 meetrows:SPAN=56:QUEUES=36 meetrows:SPAN=165:QUEUES=64:START=.46 meetrows:SPAN=106:QUEUES=6:PICK=1 meetrows:SPAN=154:QUEUES=32:PICK=2
test "$(wc -l < unions2.csv)" -eq 1056
