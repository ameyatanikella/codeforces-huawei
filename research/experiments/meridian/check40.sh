set -eu
D=research/experiments/meridian
B=bin/meridian
g++-16 -O3 -std=c++23 $D/prove40.cpp -o $B/prove40
$B/prove40
python3 $D/contract40.py build
python3 $D/audit.py contractAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .57 0,1,2,4,5,6,8,16,32,35,36,64,66,68,128,130,132,256,512,768,772
