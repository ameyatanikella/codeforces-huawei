set -eu
d=research/experiments/tidepool
python3 $d/lap.py
python3 $d/measure.py lapwing2:bin/stride/lapwing.cpp petrel2:bin/stride/petrel.cpp lapcheck2:bin/stride/lapcheck.cpp
while [ ! -s $d/linkscores.csv ];do sleep 2;done
python3 $d/four.py lap2 atoll50 1.7 lapwing:lapwing2-cpu petrel:petrel2-cpu eddy:eddyfinal-cpu
python3 $d/paired_cpu.py lapscores lapwing/eddy/lap2:lap2 petrel/eddy/lap2:lap2
