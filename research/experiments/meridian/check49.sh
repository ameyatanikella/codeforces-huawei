set -eu
D=research/experiments/meridian
B=bin/meridian
python3 $D/meet49.py build
python3 $D/audit.py meetAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .65 0,1,2,3,4,5,6,7,8,9,12,16,20,32,36,64,65,68,69,128,132,148
for i in $B/dag4147/p0{1,2,3,4,5}_s01*.in;do TRIAL=68 ROUTE_TL=.73 $B/meetAud < "$i" > /dev/null;done
