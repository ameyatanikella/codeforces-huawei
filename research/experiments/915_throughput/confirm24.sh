set -e
while [ ! -f light24.csv ] || [ "$(wc -l < light24.csv)" -lt 169 ]; do sleep 2; done
a=$(python3 choose24.py)
echo "Selected $a"
python3 hold24.py
case "$a" in
2|4|6) runner=run24.py;;
*) runner=runfast24.py;;
esac
python3 "$runner" check24 target24hold 02,04,06,08,10,17,23 2 base,$a 2
python3 gate24.py check24 "$a"
