set -eu
d=research/experiments/landfall
python3 $d/anchorline.py
python3 $d/measure.py buoy:bin/stride/buoy.cpp backwash:bin/stride/backwash.cpp
python3 $d/four.py beam_A coast50 1.7 tempo:temporelease-cpu buoy:buoy-cpu back:backwash-cpu
python3 $d/paired_cpu.py beamgains buoy/tempo/beam_A:beam_A back/tempo/beam_A:beam_A
