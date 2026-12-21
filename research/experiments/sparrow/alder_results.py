from paired import *
b=Path('bin/sparrow')
def names():
 return sorted(set([0,1048576,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,65536,131072,262144,524288]+[k+j for k in [1,2,64,128]for j in [8,16,32,512,65536,131072,262144]]))
def summary(tags):
 groups=stack(tags,'dunlin_min')
 byMode=defaultdict(list)
 for (tag,case),scores in groups.items():
  for name in scores:
   if not name.startswith('alder:'):continue
   lines=(b/tag/(case+'_'+name+'.log')).read_text().splitlines()
   m,it,ac,r,n,shared,match,hit,choices,used,win,diff,benefit,dist=map(int,next(x for x in lines if x.startswith('alder ')).split()[1:])
   assert m==int(name.split(':')[1]) and 0<=ac<=it
   if m:
    assert r>=choices>=used>=win>=benefit and n>=choices and n>=shared>=match and hit<=n and used>=diff>=benefit
    if m&1024:assert diff==0
   byMode[m].append((it,ac,r,n,shared,match,hit,choices,used,win,diff,benefit,dist))
 print('mode itM acceptedK rootsK opportunitiesK overlap% hit% attemptsK win% other% other win% levels')
 for m in sorted(byMode):
  if not(m in [0,1048576,1,2,8,32,64,128,256,512,1024,2048,65536,262144]or m&16777216):continue
  it,ac,r,n,shared,match,hit,choices,used,win,diff,benefit,dist=map(st.mean,zip(*byMode[m]))
  print('%8d %5.2f %6.1f %6.1f %6.1f %5.1f %4.1f %5.1f %5.2f %5.2f %5.2f %5.2f'%(m,it/1e6,ac/1e3,r/1e3,n/1e3,100*match/max(1,n),100*hit/max(1,n),used/1e3,100*win/max(1,used),100*diff/max(1,used),100*benefit/max(1,diff),dist/max(1,used)))
 for a,q in [([1048576,1,2,8],[0,1024]),([64],[128]),([65536],[1048576]),([1,2],[2048])]:
  delta=[]
  for r in groups.values():
   def get(z):return [r['alder:'+str(x)]for x in z if 'alder:'+str(x)in r]
   if len(get(a))==len(a)and len(get(q))==len(q):delta.append(25*(st.mean(get(a))-st.mean(get(q))))
  if len(delta)>1:print(a,q,len(delta),'%+.3f (%.3f)'%(st.mean(delta),st.stdev(delta)/math.sqrt(len(delta))))
if __name__=='__main__':summary(sys.argv[1:])
