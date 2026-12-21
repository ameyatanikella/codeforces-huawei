set -eu
D=research/experiments/meridian
python3 $D/retention.py build
python3 $D/audit.py retentionAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .48 0,1,2,4,8,16,32,64,128,255,6,12,24,31,140,191,192
