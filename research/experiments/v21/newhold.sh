set -eu
while [ ! -e r18.csv ] || [ $(wc -l <r18.csv) -lt 442 ];do sleep 2;done
python3 decide.py
python3 mkblind.py
