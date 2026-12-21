set -eu
d=research/experiments/tidepool
while [ ! -s $d/discoverscores.csv ];do sleep 2;done
python3 $d/assign.py
python3 $d/pacing.py
python3 $d/measure.py matchprobe:bin/stride/matchprobe.cpp paceeddy:bin/stride/paceeddy.cpp
python3 $d/testmatch.py
python3 $d/four.py pacemeter lagoon50 1.1 probe:paceeddy-cpu
python3 $d/pace.py
python3 $d/audit.py pacemeter loadmeter
