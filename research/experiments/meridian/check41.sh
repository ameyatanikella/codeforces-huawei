set -eu
D=research/experiments/meridian
python3 $D/release11.py build mr128 mr129 mr131 mr133 mr135 mr136
for x in mix128Aud mix135Aud;do
 python3 $D/audit.py "$x" dag4147:1,traits36411:2,order30256:0,tests:all,ex:all .49 0
done
