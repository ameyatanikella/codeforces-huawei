set -eu
D=research/experiments/meridian
python3 $D/tilt39.py build
python3 $D/audit.py tiltAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .61 0,1,2,3,5,6,7,9,10,17,33,34,35,65,66,67,97,98,99,129,257,513,1027,2051
