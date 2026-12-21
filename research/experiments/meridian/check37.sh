set -eu
D=research/experiments/meridian
python3 $D/outer.py build
python3 $D/audit.py outerAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .59 0,1,2,5,6,9,13,16,17,21,32,37,64,69,128,133
