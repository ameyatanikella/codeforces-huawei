set -eu
D=research/experiments/meridian
python3 $D/reserve.py build
for k in reserveAud reserveNAud;do
 python3 $D/audit.py "$k" spread65317:2,order30256:0,tests:all,ex:all .48 0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,18952
done
