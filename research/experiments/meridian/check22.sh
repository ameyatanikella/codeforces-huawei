set -eu
D=research/experiments/meridian
python3 $D/grain.py build
for k in grainAud grainRAud;do
 python3 $D/audit.py "$k" spread65317:2,order30256:0,tests:all,ex:all .48 0,1,2,3,4,5,6,7
done
