set -eu
d=research/experiments/aurora
while [ ! -s "$d/tempo_evidence.csv" ];do sleep 2;done
clang++ -std=c++23 -march=native -O3 -DMOCK_WIN versions/compact/tempo.cpp -o bin/stride/tempomock
python3 research/experiments/stride/releasecheck.py tempomock
python3 $d/four.py tempoguard bills 4.0 tempo:tempomock
python3 $d/tempostress.py
clang++ -std=c++23 -march=native -O3 -DMOCK_WIN bin/stride/tempostress-cpu.cpp -o bin/stride/tempostress-cpu
python3 $d/four.py temposlow bills 4.75 tempo:tempostress-cpu
python3 $d/audit_stats.py temposlow
