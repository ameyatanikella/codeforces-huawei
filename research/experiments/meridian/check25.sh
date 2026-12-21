set -eu
D=research/experiments/meridian
python3 $D/harbor.py build
python3 $D/audit.py harborAud dag4147:2,spread65317:2,order30256:0,tests:all,ex:all .58 0,32,1,4,8,16,128,256,512,1024,2048,4096,8192,16384,32768,49152,49184,57344,114688,180224,311296,65535
