"""Find two profitable exchanges requiring simultaneous reconnection and a free rotation."""
import itertools as it,subprocess,os
from pathlib import Path
def run():
 n=10;src=tuple(range(1,n+1));candidates=[]
 def path(forward,start):
  a=[start]
  while forward[a[-1]] not in a:a.append(forward[a[-1]])
  assert forward[a[-1]]==start
  return a
 for cuts in it.permutations(range(1,n),4):
  if cuts[0]!=min(cuts):continue
  adj={i:1+(i%n)for i in src}
  for x,y in zip(cuts,cuts[1:]+cuts[:1]):adj[x]=y+1
  a=path(adj,1)
  if len(a)>6 or len(a)<4:continue
  b=path(adj,min(set(src)-set(a)))
  if len(a)+len(b)!=10:continue
  for k in range(1,len(a)):
   if a[k-1] in cuts:continue
   for j in range(1,len(b)):
    if b[j-1]in cuts:continue
    order=tuple(a[:k]+b[j:]+b[:j]+a[k:])
    score=(min(j,len(b)-j,k,len(a)-k),sum(abs(v-i)for i,v in enumerate(order,1)))
    candidates.append((score,order,cuts,a,b,k,j))
 score,order,cuts,a,b,k,j=max(candidates)
 print('Cuts',cuts,'A',a,'B',b,'slot',k,'rotation',j,'final cuts',a[k-1],b[j-1])
 old=set(it.pairwise(src));new=set(it.pairwise(order))
 assert len(old-new)==6
 def reward(i,j):return 60 if (i,j)in old else 64 if (i,j)in new else 0
 def gain(p):return sum(reward(i,j) for i,j in it.pairwise(p))
 values=sorted((gain((1,*p,n)),(1,*p,n))for p in it.permutations(range(2,n)))
 assert values[-1]==(564,order) and values[-2]==(540,src) and values[-3][0]<540
 print('Enumerated',len(values),'fixed-end permutations.')
 t=['10 100 100000']+['50 10 2 3']*n
 for f in (reward,lambda i,j:0):t+=[' '.join(str(f(i,j))for j in src)for i in src]
 t+=['0','1 1']+['1 10']*(n-2)+['10 10']
 folder=Path('../v37/witness')
 path0=folder/'patch.in';path0.write_text('\n'.join(t)+'\n')
 for name,(points,result) in zip(['other','reference','winner'],values[-3:]):
  p=folder/('patch_'+name+'.out');p.write_text(' '.join(map(str,result))+'\n')
  v=subprocess.run([Path(os.environ['D'])/'score',path0,p],text=True,capture_output=True,check=True)
  print(name,*result,points,v.stdout.strip().splitlines()[-1])
if __name__=='__main__':run()
