set -e
export BINDIR=/tmp/ic24
python3 build7.py
g++ -O3 -march=native -std=c++20 -Wall lab.cpp -o "$BINDIR/lab"
python3 bench.py trial.csv 1.85 'v20,v23,lab,lab:WHEN=.4:RAMP=12:X=1.7:BR=7:JOIN=1,lab:WHEN=.2:RAMP=5:X=2.2:BR=12:REV=6:SK=6:NK=72,lab:WHEN=.1:RAMP=2:X=2.8:BR=16:SK=5:REV=5:NK=60:RATE=384,lab:WHEN=.3:RAMP=9:X=1.9:BR=12:JOIN=1:SK=5:REV=5:NK=60' 12345 /tmp/ic23/proxy1/*.in /tmp/ic23/broad1/*.in /tmp/ic23/world2/*/g*_[12].in
python3 screen.py trial.csv
