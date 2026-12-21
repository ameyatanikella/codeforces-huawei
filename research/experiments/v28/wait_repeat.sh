set -eu
until [ -f scale.csv ] && [ $(wc -l <scale.csv) -ge 226 ];do sleep 2;done
python3 repeats.py >repeat.log 2>&1
