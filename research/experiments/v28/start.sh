set -eu
while [ ! -s s12.csv ] || [ $(wc -l <s12.csv) -lt 246 ];do sleep 1;done
python3 screen.py s{1..12}.csv >development.log
bash final.sh >final.log 2>&1
