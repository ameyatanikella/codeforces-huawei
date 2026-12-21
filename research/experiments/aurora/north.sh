set -e
d=research/experiments/aurora
bash $d/ship.sh echo echo_release
bash $d/build.sh twinlight drift echo
bash $d/build.sh boreal boreal
python3 research/tools/cf_local.py generate bin/stride/north --siblings 4 --seed 18127109 -j 8
python3 $d/bench.py north1 bin/stride/north 4 1.9 aurora:aurorap echo:echop mixed:twinlight,SENS=.92,TAU=15,GOAL=1.1 boreal lands:boreal,LOC=.24,REACH=.48,TAU=12
