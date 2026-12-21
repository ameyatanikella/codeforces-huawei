set -eu
d=research/experiments/landfall
python3 $d/four.py slots_B cut50 1.7 strait:strait-cpu channel:channel-cpu tempo:temporelease-cpu repeat:temporelease-cpu eddy:eddyfinal-cpu
python3 $d/paired_cpu.py slotcheck strait/tempo+repeat/slots_B:slots_B channel/tempo+repeat/slots_B:slots_B eddy/tempo+repeat/slots_B:slots_B strait/eddy/slots_B:slots_B channel/eddy/slots_B:slots_B repeat/tempo/slots_B:slots_B
python3 $d/paired_cpu.py pooled channel/tempo/slots_A:slots_A,slots_B:slots_B strait/tempo/slots_A:slots_A,slots_B:slots_B channel/tempo/slots_A:delta_A,slots_B:slots_B strait/tempo/slots_A:delta_A,slots_B:slots_B channel/eddy/slots_A:delta_A,slots_B:slots_B strait/eddy/slots_A:delta_A,slots_B:slots_B
python3 $d/audit.py slots_A slots_B
