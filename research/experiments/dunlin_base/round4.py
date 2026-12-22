from lab import *
from evidence import compare
from baseline import contrast
from shipping import publish
from decide import order
from round2 import recall
import bridging
def candidates():
 a,b=order('bridging_a','bridging')[:2];assert [a['id'],b['id']]==[23,11]
 print(a,b,flush=True)
 return dict(dunlin10=bridging.build(base(),23),dunlin11=bridging.build(base(),11),dunlin12=bridging.build(recall(base(),34),23))
if __name__=='__main__':
 sp.run([sys.executable,'-u',f/'spoonrepeat.py'],check=False)
 print('Pivot to sequential k-opt. Do not run patch trials.',flush=True);sys.exit(0)
 batch=candidates();publish(batch)
 tags=[]
 for k,group in [('confirm4a','seven'),('confirm4b','eight')]:
  trial(k,group,0,list(batch),3.4);tags.append(k)
  compare(tags,list(batch));contrast(tags,list(batch))
