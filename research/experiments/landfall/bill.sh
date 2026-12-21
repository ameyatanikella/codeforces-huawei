set -eu
d=research/experiments/landfall
python3 $d/bill.py
python3 $d/measure.py quaybill:bin/stride/quaybill.cpp
python3 research/experiments/aurora/robustset.py price50 881428245317
cp bin/stride/price50/manifest.json $d/price50.json
python3 $d/four.py taxes_B price50 1.7 tempo:temporelease-cpu tollway:tollway-cpu tidal:tidal-cpu quaybill:quaybill-cpu
python3 $d/paired_cpu.py taxcheck tollway/tempo/taxes_B:taxes_B tidal/tempo/taxes_B:taxes_B quaybill/tempo/taxes_B:taxes_B tollway/tempo/taxes_A:taxes_A,taxes_B:taxes_B tidal/tempo/taxes_A:taxes_A,taxes_B:taxes_B
python3 $d/audit.py taxes_A taxes_B
