set -eu
d=research/experiments/aurora
while [ "$(wc -l < "$d/timedelay.csv")" -lt 401 ];do sleep 2;done
WORKERS=9 python3 $d/four.py clocktest blind50 1.7 original:origdelay-cpu sundial:sundelay-cpu
python3 $d/paired_cpu.py clock_evidence sundial/original/timedelay:timedelay sundial/original/clocktest:clocktest sundial/original/timedelay:timedelay,clocktest:clocktest
