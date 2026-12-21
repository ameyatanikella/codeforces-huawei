set -eu
D=research/experiments/meridian
python3 $D/polar.py build
python3 $D/audit.py polarAud dag4147:2,spread65317:2,order30256:0,tests:all,ex:all .54 0,1,3,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32767,30193,9421,23132,26661,19614,13665,5999,14428,9870
