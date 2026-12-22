set -e
D=research/experiments/v69
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 $D/extract.cpp -o bin/extract69
for f in bin/train68/*.in.bin;do b=${f%.bin}; DATA=$f ANSWER=$b.ans bin/extract69 < $b;done > bin/train69.bin
bin/fit68 < bin/train69.bin > $D/params
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v69.cpp -o bin/v69
python3 research/experiments/v56/panel.py panel69 0 low:v69,RANK=.2 mid:v69,RANK=.65 high:v69,RANK=1.6 reverse:v69,RANK=-.2 | tee $D/panel.log
