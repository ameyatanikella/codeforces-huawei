set -eu
D=research/experiments/meridian
python3 $D/latitude38.py build
for s in latAud lat7Aud;do
 python3 $D/audit.py "$s" dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .52 0,1,2,4,7,15,31,47,63,79,143,255,271,527,1023,551,661
done
