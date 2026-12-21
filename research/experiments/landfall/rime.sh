set -eu
d=research/experiments/landfall
while [ ! -s $d/frost_limits.csv ];do sleep 2;done
python3 $d/four.py rime_A coast50 1.7 rime:rime-cpu proof:rimeproof-cpu tempo:temporelease-cpu
python3 $d/samewalk.py rime_A
python3 $d/paired_cpu.py rimemean rime/tempo/rime_A:rime_A proof/tempo/rime_A:rime_A
python3 $d/four.py rime_B frost50 1.7 rime:rime-cpu proof:rimeproof-cpu tempo:temporelease-cpu
python3 $d/samewalk.py rime_B
python3 $d/paired_cpu.py rimehold rime/tempo/rime_B:rime_B rime/tempo/rime_A:rime_A,rime_B:rime_B proof/tempo/rime_A:rime_A,rime_B:rime_B
