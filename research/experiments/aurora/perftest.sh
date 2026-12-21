set -eu
d=research/experiments/aurora
python3 $d/lab.py timeref aurora fix bill cap continuity fast sundial regret fixed cputrace
python3 $d/lab.py timeshort aurora fix bill cap continuity fast sundial regret streamline fixed cputrace
python3 $d/lab.py timelanes aurora fix bill cap continuity fast sundial regret streamline lanes fixed cputrace
for key in timeref timeshort timelanes;do clang++ -O3 -std=c++23 -march=native bin/stride/$key.cpp -o bin/stride/$key;done
WORKERS=7 python3 $d/four.py fixedcpu blind50 0.65 base:timeref short:timeshort lanes:timelanes
python3 $d/equalwork.py samework fixedcpu
