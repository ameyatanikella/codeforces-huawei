set -eu
D=research/experiments/meridian
python3 $D/delayed42.py build
python3 $D/audit.py delayAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .57 0,1,2,4,8,9,16,17,18,24,32,64,65,72,80,88,128,256,264,320,512,528,1024,1032
