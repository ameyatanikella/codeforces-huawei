set -e
while [ "$(grep -c '^newsearch23/' global26dev.csv)" -lt 196 ]; do sleep 3; done
a=$(python3 choose26.py global26dev 5)
echo "Chosen $a"
python3 gen25.py global26fresh 462917 6 02,04,06,08,10,17,23
python3 runglobal26.py global26hold global26fresh 02,04,06,08,10,17,23 2 base,$a 2
python3 paired26.py global26hold "$a"
