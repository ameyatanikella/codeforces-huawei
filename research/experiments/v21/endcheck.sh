set -e
while [ ! -f stress.csv ] || [ $(wc -l <stress.csv) -lt 147 ];do sleep 2;done
python3 oracle.py >oracle.log 2>&1
cat oracle.log
bash replay-final.sh smoke >repeat.log 2>&1
tail -4 repeat.log
