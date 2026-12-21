set -eu
D=research/experiments/meridian
B=bin/meridian
python3 $D/moor.py build
python3 $D/audit.py moorAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .59 0,1,2,4,8,16,32,64,128,65,66,68,72,80,96,98,256,320
for x in $B/traits36411/p0{1,2,3,4,5}_s01*.in;do TRIAL=66 ROUTE_TL=.9 $B/moorAud < "$x" > /dev/null; done
