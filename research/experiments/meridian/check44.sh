set -eu
D=research/experiments/meridian
python3 $D/orbit44.py build
python3 $D/audit.py orbitAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .59 0,1,2,3,4,7,8,9,10,11,16,32,64,128,256,264,512,523,1024,1032
