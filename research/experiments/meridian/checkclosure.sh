set -eu
D=research/experiments/meridian
python3 $D/closure.py build & x=$!
python3 $D/learn.py build
wait "$x"
for arm in closure closureN learn learnN;do
 python3 $D/audit.py ${arm}Aud traits36411:2,order30256:1,tests:all,ex:all .55 0,1,2,4,8,16,32,64,128,256,132,133,183,217,379,511,512,768,770
done
