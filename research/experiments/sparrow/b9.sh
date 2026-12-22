set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/martin.py 390 > "$B"/martin.pack
wc -lc "$B"/martin_min.cpp
bash "$D"/compile.sh martin martin_min glide floats floatcheck purse motion coil
python3 "$D"/differential.py test | tee "$B"/dptest.log
python3 "$D"/check.py martin | tee "$B"/martin.check
test -f versions/compact/martin.cpp
