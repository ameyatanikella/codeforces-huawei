set -eu
D=research/experiments/meridian
python3 $D/beacon.py build
python3 $D/audit.py beaconAud dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .54 0,1,2,3,4,8,16,32,64,128,256,512,1024,2048,4096,8191,127,511,255,499
