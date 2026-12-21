set -eu
d=research/experiments/aurora
while [ "$(wc -l < "$d/meridianA.csv")" -lt 201 ];do sleep 5;done
python3 $d/retry_cpu.py meridianA
python3 $d/paired_cpu.py compass_pair meridian/compass/meridianA_paired:sailtest meridian/summit+repeat/meridianA_paired:sailtest
while [ "$(wc -l < "$d/reach50.csv")" -lt 1401 ];do sleep 5;done
python3 $d/retry_cpu.py reach50
python3 $d/paired_cpu.py reach_pair harbor/sail/reach50_paired:reach50_paired beacon/sail/reach50_paired:reach50_paired sail/summit+repeat/reach50_paired:reach50_paired
python3 $d/gate.py reach50_paired
