set -eu
d=research/experiments/aurora
python3 $d/jetty.py
python3 $d/measure.py jetty:bin/stride/jetty.cpp keel:bin/stride/keel.cpp
while [ ! -s "$d/temposlow_details.csv" ];do sleep 2;done
python3 $d/four.py porttest tidal50 1.7 jetty:jetty-cpu keel:keel-cpu cove:cove-cpu
python3 $d/paired_cpu.py port_evidence jetty/cove/porttest:porttest keel/cove/porttest:porttest jetty/gem/porttest:tidal keel/gem/porttest:tidal cove/gem/porttest:tidal
