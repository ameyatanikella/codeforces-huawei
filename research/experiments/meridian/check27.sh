set -eu
D=research/experiments/meridian
python3 $D/channel.py build
python3 $D/audit.py channelAud traits36411:2,order30256:0,tests:all,ex:all .51 0,1,2,4,8,16,32,64,128,18,36,68,164,255
