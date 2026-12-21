set -euo pipefail
export BINDIR=/tmp/ic22
while (( $(wc -l <screen19.csv)<321 ));do sleep 1;done
python3 bench.py adverse.csv 2 v20,v21:DOSE=.9335,v22:DOSE=.90 12345 "$BINDIR"/proxy{0,1}/*.in
python3 report.py adverse.csv
python3 oraclebound.py
