set -eu
D=research/experiments/meridian
export WORKERS=6 CLOCKED=1
PYTHONPATH=$D python3 - <<'PY'
from cpu import *
from market import market
from combo import combine
from north import corrected,source
from crossing import audit
z=market(kagu());m=market(combine(kagu(),2));e=market(corrected(source(),1)).replace('limitR=.34;','limitR=.50;').replace('fade=.075;','fade=.058;')
cpumany({'market':z,'mlearn':m,'mhigh':e}|published(['mr14']))
def checked(v):return audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))
many({'mkAud':checked(m),'mkAud2':checked(e)})
PY
python3 $D/audit.py mkAud traits36411:1,spread65317:1,tests:all,ex:all .36 0,1,2,4,8,16,17,32,64,91,128,189,277,384,427
python3 $D/audit.py mkAud2 budget23481:1,dag4147:2,tests:all,ex:all .36 0,1,2,4,8,16,17,32,64,91,128,189,277,384,427
python3 $D/panel.py mkt1 flat64031:0,shared32567:0 2.0 140334 market:0 market:1 market:2 market:4 market:8 market:16 market:17 market:32 market:64 market:128 market:149 market:256 market:273 mlearn:0 mlearn:8 mlearn:17 mlearn:128 mhigh:0 mhigh:8 mhigh:17 mhigh:128 mr01 mr07 mr09 dunlin apexr1a mr14 pricing:0
