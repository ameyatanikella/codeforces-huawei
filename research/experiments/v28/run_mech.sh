set -eu
until [ -s repeat.csv ] && [ $(wc -l <repeat.csv) -ge 226 ];do sleep 2;done
python3 mechanism.py >mechanism.log 2>&1
