from pathlib import Path
import sys
from build import build
d=Path(__file__).parent
s=(d/'rank.cpp').read_text()
# Keep the search objective and acceptance rule unchanged. Vary how
# long to look for an alternative given the current provisional bill.
def budget(s,cond):
 return s.replace('&&more.b)continue;', '&&more.b&&('+cond+'))continue;')
def order(s,strength):
 return s.replace('    gain+=min(ceiling,weightR*opt);', '''    double fee=h.dC*price*INV_B+h.dEi*.000002;
    gain+=min(ceiling,weightR*opt-STRENGTH*clamp(fee,-.35*scal,.35*scal));'''.replace('STRENGTH',strength))
v={'thrift':budget(s,'more.dC*price*INV_B+more.dEi*.000002<0.'),'toll':order(s,'.12'),'charge':order(s,'.28'),'relax':budget(s,'more.dC<=0||more.dEi<=0')}
build(v,sys.argv[1:])
