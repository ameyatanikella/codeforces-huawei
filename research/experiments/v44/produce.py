"""Freeze and reproduce selected v44 candidates from the locked v38 parent."""
from pack import *
from deterministic import fixed
import compass,defect,cycle,directed
def build(plan):
 if plan in ('receiver','quint','quintLite','twin','thermal','quintHead','loosen','thaw'):
  from second import alter
  return alter(plan)
 if plan.startswith('qual_'):
  from strip import simplify
  return simplify(build(plan.removeprefix('qual_')))
 if plan=='dualDefault':return defect.change(base(),dict(DELAY=.2,ANGLE=0,ANCHOR=4))
 if plan=='cachedCompass':return compass.modify(base(),{})
 if plan=='fusion':return compass.modify(defect.change(base(),dict(DELAY=.2,ANGLE=0,ANCHOR=4)),dict(EVERY=255))
 if plan=='stair':return cycle.change(base(),{})
 if plan=='early44':return directed.edit(base(),dict(SPLIT=0,RISK=.85,ANCHOR=5))
 if plan=='balance44':return directed.edit(base(),dict(SPLIT=.23,MIX=.43,BILL=1.85,RISK=1.28,ANCHOR=6))
 if plan=='scarce44':return directed.edit(base(),dict(SPLIT=0,RISK=1.24,BILL=.52,SORT=1,ANCHOR=5))
 if plan=='directed':return directed.edit(base(),{})
 raise ValueError(plan)
extras=['finder','candidates','forced','positions','regret','endpoint','changes','observe','select','change','slope','charge','difference','delta']
def prepare(plan,test=False):
 src=build(plan)
 compact=release(src,plan,extra=[] if plan=='cachedCompass'else extras)
 if test:
  # Preserve the same renaming and packing when making an offline parity test.
  ops,rename,cut,hash0=json.loads((b/(plan+'.edits')).read_text())
  fixed_src=fixed(src)
  p,_=patch(fixed_src)
  p=re.sub(r'\b[A-Za-z_]\w*\b',lambda q:rename.get(q[0],q[0]),p)
  (b/('fixed_'+plan+'.cpp')).write_text(p+'\n')
  (b/('fixed_'+plan+'_readable.cpp')).write_text(fixed_src)
if __name__=='__main__':
 for plan in sys.argv[1:]:prepare(plan,True)
