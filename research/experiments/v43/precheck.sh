set -eu
B=bin/v43_study
D=research/experiments/v43
R=research/results/v43
python3 "$D"/pack.py primary:bids bridge:relay >"$R"/packing.log
bash "$D"/compile.sh primary primary_readable bridge >"$R"/compile.log 2>&1
D="$B" bash research/experiments/v36/checkwin.sh primary
bash "$D"/price_test.sh "$B"/primary_readable.cpp >"$R"/price.log
python3 "$D"/assignment_check.py "$B"/primary_readable.cpp >"$R"/assignment.log
python3 "$D"/alt_test.py "$B"/bridge_readable.cpp >"$R"/ejections.log
python3 "$D"/transport_test.py "$B"/transport.cpp >"$R"/transport.log
python3 "$D"/check.py "$B"/primary_readable.cpp >"$R"/sanitizer.log
python3 "$D"/verify.py "$B"/primary_readable.cpp "$B"/primary.cpp >"$R"/fixed.log
cat "$R"/{packing,price,assignment,ejections,transport,sanitizer,fixed}.log
