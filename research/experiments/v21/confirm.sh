set -e
while [ $(wc -l <r11.csv) -lt 337 ]; do sleep 2; done
python3 assemble.py screen
g++ -std=c++20 -O3 -march=native -Wall lab.cpp -o /tmp/ic21/lab
g++ -std=c++20 -O3 -march=native -Wall compact.cpp -o /tmp/ic21/cand
python3 bench.py r12.csv 2 v20,cand,lab:LOCAL=0:BAND=54,lab:CH=.18:LOCAL=0:SCHED=.32,lab:FQ=12:MODE=3:EXTRA=.15:LOCAL=1,lab:SOFT=.97:CH=.08:LOCAL=0:CUT=.93 12345 ../research_v20/bench_shadow_{holdout,r5}/*.in ../research_v20/improvement_holdout_inputs/{fp,hard,tf}/*[0-2].in
python3 report.py r12.csv
