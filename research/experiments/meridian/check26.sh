set -eu
D=research/experiments/meridian
python3 $D/compass.py build
python3 $D/audit.py compassAud traits36411:2,order30256:0,tests:all,ex:all .46 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15
