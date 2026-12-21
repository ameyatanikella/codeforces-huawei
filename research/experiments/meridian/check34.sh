set -eu
D=research/experiments/meridian
python3 $D/axis.py build
python3 $D/audit.py axisAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .51 0,1,2,4,8,16,32,64,128,256,511,249,121,154,310,45
