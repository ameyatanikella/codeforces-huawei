set -eu
d=research/experiments/landfall
while [ ! -s $d/snowgains.csv ];do sleep 2;done
python3 $d/samewalk.py snow_A
python3 $d/four.py snow_B frost50 1.7 tempo:temporelease-cpu frost:frostfinal-cpu proof:frostproof-cpu wake:wake-cpu eddy:eddy-cpu
python3 $d/samewalk.py snow_B
python3 $d/paired_cpu.py snowhold frost/tempo/snow_A:snow_A frost/tempo/snow_B:snow_B frost/tempo/snow_A:snow_A,snow_B:snow_B proof/tempo/snow_B:snow_B wake/tempo/snow_B:snow_B eddy/tempo/snow_B:snow_B wake/tempo/flow_A:flow_A,snow_B:snow_B eddy/tempo/flow_A:flow_A,snow_B:snow_B
