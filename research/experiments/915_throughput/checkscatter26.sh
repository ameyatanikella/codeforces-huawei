set -e
while [ ! -f scatter26dev.csv ] || [ "$(grep -c '^newsearch23/' scatter26dev.csv)" -lt 140 ];do sleep 2;done
a=$(python3 choose26.py scatter26dev 3)
echo "Chosen $a"
python3 gen25.py scatter26fresh 591643 6 02,04,06,08,10,17,23
python3 runscatter26.py scatter26hold scatter26fresh 02,04,06,08,10,17,23 2 base,$a 2
python3 paired26.py scatter26hold "$a"
