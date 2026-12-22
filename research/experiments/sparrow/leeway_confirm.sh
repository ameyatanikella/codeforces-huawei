set -e
export PYTHONPATH=research/experiments/sparrow
python3 - <<'PY'
from leeway_pilot import *
tags=[]
for j,g in enumerate(('pampas','clearing')):
 tag='leewayMore'+str(j)
 trial(tag,g,2,['leeway:0','leeway:17'],3.39,401981+j)
 report(tag)
 tags.append(tag)
summary(tags)
PY
