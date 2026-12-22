from lab import *
from decide import order
from shipping import publish
from evidence import compare
from round2 import recall
import intake
def candidates():
 z=base()
 a=order('intake_a','intake')
 assert a[0]['id']==1221 and a[1]['id']==23
 good=recall(z,34);assert good==Path('research/sources/former_names/solver_dunlin05.cpp').read_text()
 return dict(dunlin07=intake.build(z,1221),dunlin08=intake.build(good,1221),dunlin09=intake.build(z,23))
if __name__=='__main__':
 batch=candidates()
 publish(batch)
 names=list(batch)+['dunlin05']
 tags=[]
 for name,group in [('confirm3a','five'),('confirm3b','six')]:
  trial(name,group,0,names,3.4)
  tags.append(name);compare(tags,names)
 report(tags,names)
