set -eu
D=research/experiments/meridian
python3 $D/history47.py build
python3 $D/audit.py traceAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .62 0,1,2,3,4,5,6,7,8,12,16,20,32,36,64,68,128,132,256,260,512,516,1024,1028,1092,1108
