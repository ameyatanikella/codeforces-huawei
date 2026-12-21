set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-6} CLOCKED=1
python3 $D/learn.py build
for arm in learn learnN;do
 python3 $D/audit.py ${arm}Aud dag4147:2,wide38681:2,tests:all,ex:all .37 0,1,2,4,8,16,32,64,128,256,132,133,183,217,379,511,512,768,770
done
