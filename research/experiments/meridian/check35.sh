set -eu
D=research/experiments/meridian
python3 $D/dividend.py build
python3 $D/audit.py dividendAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .53 0,1,2,4,8,16,32,64,128,256,512,1023,519,324,65,75,19,20,37,42
