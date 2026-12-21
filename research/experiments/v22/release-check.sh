set -euo pipefail
while (( $(wc -l <second.csv)<501 ));do sleep 1;done
shasum -c freeze.txt
shasum -c dual.txt
python3 summarize.py |tee summary.log
grep -q 'False' summary.log
python3 make-report.py
python3 package.py
bash smoke-replay.sh
