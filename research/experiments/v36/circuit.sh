set -e
bash build.sh circuit
for x in seeds short; do
 python3 runpost.py circuit_${x} ${x} .48 circuit circuit:WIDTH=8:CAP=12:BILL=.85:DEPTH=9:SAC=.3 circuit:WIDTH=12:CAP=20:BILL=.2:NOISE=.05:GAP=.07 circuit:WIDTH=36:CAP=30:TYPE=2:NOISE=.14:DEPTH=15 circuit:WIDTH=27:CAP=24:GAP=.26:BILL=.9:NOISE=.22
done
