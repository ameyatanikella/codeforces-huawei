set -eu
D=research/experiments/meridian
python3 $D/parts.py build
python3 $D/audit.py partsAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .63 0,1,2,4,8,16,32,64,128,256,512,1024,2048,4095,132,610,1097,76,143,2178,70
