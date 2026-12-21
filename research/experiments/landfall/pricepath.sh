set -eu
d=research/experiments/landfall
python3 $d/pricepath.py
python3 $d/measure.py tollway:bin/stride/tollway.cpp tidal:bin/stride/tidal.cpp
while [ ! -s $d/halves_paired.csv ];do sleep 1;done
python3 $d/four.py taxes_A ice50 1.7 tempo:temporelease-cpu tollway:tollway-cpu tidal:tidal-cpu
python3 $d/paired_cpu.py taxgains tollway/tempo/taxes_A:taxes_A tidal/tempo/taxes_A:taxes_A tollway/tempo/taxes_A:fjord_B tidal/tempo/taxes_A:fjord_B
