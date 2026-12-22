"""Experiments on competing third cuts and failed chain contexts."""
from workshop import *
import glacier,twill,cordage,turning,json
def other(z):
 a='''  int w=k+(side?t:-t);
  if(w>mx||w<mn)w=side?mn+t-1:mx-t+1;
  if(w<mn||w>mx)break;'''
 h='''  int w=k+(side?t:-t);
  // For a forward connection, either take a piece beginning at v to
  // the left or a piece ending at u to the right. After the first
  // two trials use the other component of the feasible cut domain.
  if(t>=2&&i<j){
   if(t==2){
    int jump=int(a>>43&7)<coalP?(side?coalBwd[u]:coalFwd[v]):gap;
    if(side){
     if(WindowPenalty::distance(u,j-1)>8)break;
     k=max(0,i-jump);
    }else{
     if(WindowPenalty::distance(v,i)>8)break;
     k=min(N,j+jump);
    }
   }
   w=k+(side?2-t:t-2);
   if(side&&w<0)w=i-1;
   if(!side&&w>N)w=j+1;
   if(t==3&&(side?i==1:j==N-1))break;
  }else{
   if(w>mx||w<mn)w=side?mn+t-1:mx-t+1;
   if(w<mn||w>mx){
    if(i>j)break;
    b>>=12;continue;
   }
  }'''
 assert z.count(a)==1
 return z.replace(a,h)
def far(z):
 # A move that fails because we are at the bottom of a chain should not
 # deny a larger search reaching the same route. Also distinguish a
 # failed extra branch from a fresh decision that can try two neighbors.
 def sub(a,v):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,v)
 sub('int when;float room;} saved','int when;float room;int reach;} saved')
 sub(' float budget=room;', ''' float budget=room;
 int reach=min(depth,3)+(depth&&!retried);''')
 sub('cell.key==index&&tide.at-cell.when<4800', 'cell.key==index&&cell.reach>=reach&&tide.at-cell.when<4800')
 sub('cell={index,tide.at,budget};','cell={index,tide.at,budget,reach};')
 return z
def proposals():
 p=glacier.adapt(dunlin(),53)
 assert safe(p)==Path('research/sources/former_names/solver_peafowl.cpp').read_text()
 choices=json.load(open(d/'cordage_frozen.json'))
 def joint(z):return cordage.make(z,choices['options'],choices['axes'])
 assert safe(joint(dunlin()))==Path('research/sources/former_names/solver_sandgrouse.cpp').read_text()
 return dict(needletail=other(p),finfoot=joint(p),motmot=far(twill.make(dunlin(),['aging'])))
if __name__=='__main__':
 batch=proposals()
 if 'publish' in sys.argv:
  release(batch,level=618,goal=65970)
 else:
  for k,v in batch.items():print(k,len(v),v.count('{')-v.count('}'))
