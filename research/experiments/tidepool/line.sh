set -eu
d=research/experiments/tidepool
tag=$1; data=$2; seed=$3; gate=$4;shift 4
while [ ! -s $d/$gate.csv ];do sleep 2;done
if [ ! -f bin/stride/$data/manifest.json ];then
 python3 research/experiments/aurora/robustset.py $data $seed
fi
cp bin/stride/$data/manifest.json $d/$data.json
params=''; exes=''; stats=''
for nm in "$@";do
 if [ ! -e bin/stride/$nm-cpu ];then params="$params $nm:bin/stride/$nm.cpp";fi
 exes="$exes $nm:$nm-cpu"
 for r in eddy tempo;do stats="$stats $nm/$r/$tag:$tag"; done
done
if [ -n "$params" ];then python3 $d/measure.py $params;fi
python3 $d/four.py $tag $data 1.7 eddy:eddyfinal-cpu tempo:temporelease-cpu $exes
python3 $d/paired_cpu.py ${tag}scores $stats
python3 $d/audit.py $tag
