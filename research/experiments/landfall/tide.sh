set -eu
d=research/experiments/landfall
python3 $d/four.py delta_A delta50 1.7 tempo:temporelease-cpu eddy:eddyfinal-cpu meter:eddymeter-cpu shoal:shoal-cpu
python3 $d/paired_cpu.py deltagains eddy/tempo/delta_A:delta_A eddy/tempo/flow_A:flow_A,snow_B:snow_B,delta_A:delta_A meter/tempo/delta_A:delta_A shoal/tempo/delta_A:delta_A shoal/eddy/delta_A:delta_A
python3 $d/audit.py delta_A
python3 $d/meter_report.py
