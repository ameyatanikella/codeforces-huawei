set -eu
D=research/experiments/meridian
python3 $D/field.py build
for k in fieldAud fieldNAud;do
 python3 $D/audit.py "$k" spread65317:2,order30256:0,tests:all,ex:all .48 0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,2320,6433
done
