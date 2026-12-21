set -eu
D=research/experiments/meridian
B=bin/meridian
python3 $D/ferry.py build
python3 $D/audit.py ferryAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .57 0,1,2,4,8,16,24,64,80,83,91,51,19,18,3,27,84
for i in $B/dag4147/p0{1,2,3,4,5}_s01*.in;do TRIAL=83 ROUTE_TL=.83 $B/ferryAud < "$i" > /dev/null;done
