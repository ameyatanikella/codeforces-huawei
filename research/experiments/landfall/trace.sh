set -eu
d=research/experiments/landfall
python3 $d/trace.py
python3 $d/measure.py eddytrace:bin/stride/eddytrace.cpp channeltrace:bin/stride/channeltrace.cpp straittrace:bin/stride/straittrace.cpp
while [ ! -s $d/pooled.csv ];do sleep 2;done
python3 $d/balance.py
python3 $d/four.py cuttrace delta50 0.72 eddy:eddytrace-cpu channel:channeltrace-cpu strait:straittrace-cpu
python3 $d/showtrace.py
