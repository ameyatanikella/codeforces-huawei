set -eu
D=research/experiments/meridian
python3 $D/frontier.py build
python3 $D/audit.py frontierAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .54 0,1,2,4,8,16,32,64,128,256,512,1023,510,27,194,260,596
