set -eu
d=research/experiments/tidepool
python3 $d/links.py
python3 $d/measure.py mooring:bin/stride/mooring.cpp hawser:bin/stride/hawser.cpp
python3 $d/four.py link1 atoll50 1.7 eddy:eddyfinal-cpu tempo:temporelease-cpu mooring:mooring-cpu hawser:hawser-cpu
python3 $d/paired_cpu.py linkscores mooring/eddy/link1:link1 hawser/eddy/link1:link1 mooring/tempo/link1:link1 hawser/tempo/link1:link1
