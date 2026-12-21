set -euo pipefail
while [ ! -s s13.csv ] || [ $(wc -l <s13.csv) -lt 281 ];do sleep 1;done
python3 crossbench.py >crossbench.log
