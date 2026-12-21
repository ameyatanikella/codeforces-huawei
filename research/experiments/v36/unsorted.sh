set -eu
bash build.sh post36base unsorted
export WORKERS=6
python3 viewrun.py stitch1 ledger .304 post36base post36base:WIDTH=625 views:VIEWS=0:POPULAR=.053:SLOTS=.037 unsorted unsorted:WIDTH=615 unsorted:WHEN=2 unsorted:WHEN=1:BONUS=.10:FEE=.11 unsorted:WHEN=1:BONUS=.21:FEE=.01:MAXP=.9 unsorted:WHEN=2:BONUS=-.06:MAXP=2.7 unsorted:WHEN=2:BONUS=.37:MAXP=.68 unsorted:WHEN=1:BONUS=.55:FEE=.06:WIDTH=662
test "$(wc -l < stitch1.csv)" -eq 968
