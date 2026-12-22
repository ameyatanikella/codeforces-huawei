from lab import *
from decide import order
from shipping import publish
from evidence import compare
import reserve,outcome

def recall(z,v):
 r=outcome.build(z,v)
 if not (v&2):
  start=r.index(' struct End{',r.index('struct Recall{'))
  end=r.index('} remembered;',start)
  r=r[:start]+r[end:]
  r=r.replace('    if(remembered.mode&2)remembered.learn(u.i,u.j,x,y);','').replace('  tc=remembered.offer(s,g,options,tc);','')
 if not (v&16)and v&2:
  start=r.index('  if(mode&16&&tc==stop)')
  end=r.index('  return tc;',start)
  r=r[:start]+r[end:]
 if not (v&8)and v&2:
  start=r.index('  if(mode&8){',r.index('struct Recall{'))
  end=r.index('  int i=x<0',start)
  r=r[:start]+r[end:]
 return r
def candidates():
 a,b=[order(n+'_a',n)[0]for n in ('reserve','outcome')]
 for x in [a,b]:print(x,flush=True)
 z=base()
 x=reserve.build(z,a['id'])
 y=recall(z,b['id'])
 w=recall(x,b['id'])
 return dict(dunlin04=x,dunlin05=y,dunlin06=w),dict(reserve=a,outcome=b)
if __name__=='__main__':
 batch,config=candidates()
 with (f/'choice2.json').open('x')as dest:json.dump(config,dest)
 publish(batch)
 tags=[]
 for name,group in [('confirm2a','three'),('confirm2b','four')]:
  trial(name,group,1,list(batch)+['base'],3.4)
  tags.append(name);compare(tags,list(batch)+['base'])
 report(tags,list(batch)+['base'])
