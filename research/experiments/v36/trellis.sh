set -eu
bash build.sh trellis
WORKERS=6 python3 arcrun.py ledger 1.54 study0,study1,study2,study3 trellis:ROWS=1680:BEG=.28
python3 nets.py ledger
python3 stats.py ledger.csv
