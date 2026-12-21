set -eu
D=research/experiments/meridian
B=bin/meridian
python3 $D/cascade.py build
python3 $D/audit.py cascadeAud dag4147:2,spread65317:2,order30256:0,tests:all,ex:all .55 0,1,2,3,4,8,16,32,64,128,256,512,1024,2048,1031,1157
for pair in 0 1 2 3 4 5 6 7 16 129 1025 1159;do
 TRIAL=$pair ROUTE_TL=.6 $B/cascadeAud < research/tests/tests/prec_500.in > /dev/null
done
