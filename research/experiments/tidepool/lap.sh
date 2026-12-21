set -eu
d=research/experiments/tidepool
python3 $d/lap.py
python3 $d/measure.py lapwing:bin/stride/lapwing.cpp petrel:bin/stride/petrel.cpp lapcheck:bin/stride/lapcheck.cpp
while [ ! -s $d/linkscores.csv ];do sleep 2;done
python3 $d/four.py lap1 atoll50 1.7 lapwing:lapwing-cpu petrel:petrel-cpu eddy:eddyfinal-cpu
python3 $d/paired_cpu.py lapscores lapwing/eddy/lap1:lap1 petrel/eddy/lap1:lap1 lapwing/eddy/lap1:link1 petrel/eddy/lap1:link1 lapwing/tempo/lap1:link1 petrel/tempo/lap1:link1
