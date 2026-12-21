set -e
python3 gls.py
g++ -O3 -std=c++20 -march=native gls.cpp -o "$BINDIR/gls"
python3 run.py gs dev 1.85 'v20,v27b,gls,gls:PEN=.11:RATE=.035:WHEN=.35,gls:MODE=1:PEN=.09:RATE=.12:STEP=262144,gls:MODE=3:PEN=.16:WHEN=.61:RATE=.06'
python3 screen.py gs
