"""Teach the existing repair memory the final state of a sequence.
It already remembers the first suggested move for the weakest cut.
A successful continuation can replace both of those suggested arcs.
Cache its terminal neighbors on every affected seam. An optional inverse
example comes from restoring an unsuccessful opening."""
from loon import *
import sys,os
def learn(z,all_levels=False,changed=False,reverse=False):
 def sub(x,y,n=1):
  nonlocal z
  assert z.count(x)==n,(x,z.count(x))
  z=z.replace(x,y)
 k=' if(g>0){\n  int u=s.p[g-1],v=s.p[g];'
 code=''' // After rotating A B into B A, the old successor at cut j
 // is the new head at cut j+1, with three cuts in total.
 auto recordEnd=[&](int direction){
  for(int j=0;j<3;j++){
   int k=(j+direction)%3;
   int a=tails[depth][j],b=heads[depth][k];
   if(a<0||b<0)continue;
   int x=s.at(s.pos[b]-1),y=s.at(s.pos[a]+1);
   if(a==x)continue;
   CHECK
   reply.write({short(a),short(b),short(x),short(y)});
  }
 };
'''
 code=code.replace('CHECK','if(direction&&x==tails[depth][k]&&y==heads[depth][j])continue;'if changed else'')
 sub(k,code+k)
 k='    turn(s,w,h,p);return true;'
 finish='recordEnd(1);' if all_levels else 'if(depth==prevDepth)recordEnd(1);'
 sub(k,'    turn(s,w,h,p);'+finish+'return true;')
 sub('reply.write(way);return true;', 'reply.write(way);'+finish+'return true;',2)
 if reverse:sub('turn(s,w,inv,-v);cell=', 'turn(s,w,inv,-v);if(depth==prevDepth)recordEnd(0);cell=')
 return z
def gull():return learn(dunlin())
def barbet():return learn(dunlin(),True,True)
def munia():return learn(dunlin(),True,False,True)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and z.count('recordEnd(1)')==3
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
