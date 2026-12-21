set -eu
d=research/experiments/landfall
python3 $d/slot.py
python3 $d/measure.py strait:bin/stride/strait.cpp channel:bin/stride/channel.cpp
python3 $d/four.py slots_A delta50 1.7 strait:strait-cpu channel:channel-cpu tempo:temporelease-cpu
python3 $d/paired_cpu.py slotgains strait/tempo/slots_A:slots_A channel/tempo/slots_A:slots_A strait/eddy/slots_A:delta_A channel/eddy/slots_A:delta_A
