from lab import *
from decide import order
from shipping import publish
import forward
def middle(z):
 a='double frac=(t-start)*invDur;fraction=frac;'
 assert z.count(a)==1
 return z.replace(a,'''double t0=(t-start)*invDur;
   // Keep Dunlin's initial exploration almost unchanged, extend
   // the middle of the search and shorten the repetitive cold tail.
   double elbow=t0+1.52*t0*(1.-t0)*(1-2*t0);
   double frac=clamp(min(.993*t0+.007,elbow),0.,1.);
   fraction=frac;''')
def options():
 a=order('pace_a','pace')[0];assert a['id']==25
 r=order('forward_a','forward')
 for h in r[:3]:print(h,flush=True)
 k=r[0]['id'];assert k in [1,2,4,5,6,8,9,20,21,36,37,100,101]
 z=base()
 first=middle(z);second=forward.build(z,k)
 merged=forward.build(first,k)
 return dict(dunlin01=first,dunlin02=second,dunlin03=merged),k
if __name__=='__main__':
 batch,k=options()
 assert all('STUDY' not in z for z in batch.values())
 with (f/'choice1.json').open('x')as dest:json.dump(dict(pace=25,forward=k,variant=list(batch)),dest)
 publish(batch)
 for name,folder in [('confirm1a','three'),('confirm1b','four')]:
  trial(name,folder,0,list(batch)+['base'],3.4)
  report([name])
 report(['confirm1a','confirm1b'])
