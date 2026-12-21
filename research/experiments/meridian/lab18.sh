set -eu
D=research/experiments/meridian
python3 $D/softcap.py build
for k in softcutAud softcutNAud softlearnAud softlearnNAud;do
 python3 $D/audit.py "$k" spread65317:2,order30256:0,tests:all,ex:all .40 256,257,258,260,264,272,288,320,352,768,1024,1288,1792
done
