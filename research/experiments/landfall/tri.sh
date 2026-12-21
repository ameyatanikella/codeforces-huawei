set -eu
d=research/experiments/landfall
python3 $d/triangle.py
python3 $d/measure.py tack:bin/stride/tack.cpp gimbal:bin/stride/gimbal.cpp
python3 $d/four.py tri_A coast50 1.7 tempo:temporelease-cpu tack:tack-cpu gimbal:gimbal-cpu
python3 $d/paired_cpu.py trigains tack/tempo/tri_A:tri_A gimbal/tempo/tri_A:tri_A
