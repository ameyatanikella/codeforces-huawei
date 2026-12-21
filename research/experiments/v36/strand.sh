set -eu
bash build.sh strand
python3 builder.py strandcheck
g++ -O2 -std=c++20 -DTESTING36 -DSOLVER="\"$D/strandcheck.cpp\"" checkstrand.cpp -o "$D/checkstrand"
"$D/checkstrand"
export WORKERS=6
python3 viewrun.py strand1 ledger .286 views:VIEWS=0:POPULAR=.053:SLOTS=.037 strand strand:RUNS=1:LANES=3:TICKETS=155 strand:RUNS=1:LANES=2:TICKETS=267 strand:RUNS=1:LANES=5:CARRY=15:TICKETS=14 strand:RUNS=1:LANES=2:CARRY=8:TICKETS=48 strand:RUNS=4:STYLE=3:LANES=2:TICKETS=105 strand:RUNS=6:STYLE=2:LANES=4:TICKETS=25 strand:RUNS=4:STYLE=4:LANES=4:CARRY=14:TICKETS=14 strand:RUNS=8:STYLE=4:LANES=2:CARRY=72:TICKETS=24 strand:RUNS=8:STYLE=3:LANES=3:CARRY=10:TICKETS=5 strand:RUNS=2:STYLE=4:LANES=4:CARRY=9:TICKETS=103
test "$(wc -l < strand1.csv)" -eq 1056
