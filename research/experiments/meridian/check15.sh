set -eu
D=research/experiments/meridian
B=bin/meridian
python3 $D/audit.py directAud dag4147:2,wide38681:2,tests:all,ex:all .32 0,9,512,2,9,512,0,9,512
for arm in splice spliceN race raceN imprint imprintN;do
 python3 $D/audit.py ${arm}Aud dag4147:2,wide38681:2,tests:all,ex:all .38 0,1,2,4,8,16,32,64,128,256,133,183,217,379,511,512,1024,2048,2064,1536,4096
done
python3 $D/sample.py branchsample spread65317:2:0:15,order30256:1:0:10,dag4147:1:0:15,tough70891:1:0:15,traits36411:1:0:10 1.65
$B/fit $B/branchsample 65 >$D/fit1.txt
