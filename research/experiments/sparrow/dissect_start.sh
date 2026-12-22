set -e
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/dissect.py make
bash "$D"/compile.sh dissect
export PYTHONPATH=$D
python3 -u - <<'PY'
from dissect import *
tags=[]
for j,panel in enumerate(['1,4,7,10,13,16,19,22,25','2,5,8,11,14,17,20,23','3,6,9,12,15,18,21,24']):
 tag='dissectBlock'+str(j)
 os.environ['PANEL']=panel
 trial(tag,'pampas',0,['dissect:'+str(i)for i in masks()],3.39,4405165)
 tags.append(tag)
 report(tags)
 summary(tags)
PY
