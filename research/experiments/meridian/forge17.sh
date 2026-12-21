set -eu
D=research/experiments/meridian
python3 $D/cstudy.py build & a=$!
python3 $D/weave.py build
wait "$a"
for k in weaveAud weaveNAud;do
 python3 $D/audit.py "$k" spread65317:2,order30256:0,tests:all,ex:all .48 0,1,2,4,8,16,32,64,128,256,260,293,548,312,196
done
python3 $D/cstudy.py test >$D/ctstats.txt
