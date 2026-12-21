"""Compare the sign treatment against reversed scores and the same random
draw. Each contrast collapses the other axes before aggregating cases."""
from paired import *
b=Path('bin/sparrow')
series=[0,1,2,4,8,64,128,256,512,1024,2048]
def modes():return [v+j for v in series for j in [0,16,32,48]]+[8192]
def diagnostics(tags):
 p=stack(tags,'loon_min');rows=defaultdict(list)
 for (tag,case),scores in p.items():
  for nm in scores:
   if not nm.startswith('wake:'):continue
   k=int(nm.split(':')[1])
   f=b/tag/(case+'_'+nm+'.log')
   vals=next(t for t in f.read_text().splitlines()if t.startswith('wake ')).split()[1:]
   m,it,ac,tick,tot,used,duels,win,keep,ch,checks=map(int,vals)
   assert k==m and tot>=used>=duels>=0 and ac>=win>=keep>=0 and used>=win and (not (k&4096) or checks)
   rows[k].append([it,ac,tick,tot,used,duels,win,keep,ch,checks])
 print('runs',sum(map(len,rows.values())),'checks',sum(t[-1]for v in rows.values() for t in v))
 print('rule  stepsM  asked%  comparisons%  accepted%  retained%')
 for i in range(4):
  group=[t for k,v in rows.items() if (k//16)%4==i and not k&8192 for t in v]
  if not group:continue
  it,ac,tick,tot,used,duels,win,keep,ch,checks=map(sum,zip(*group))
  print('%4d %7.2f %7.1f %10.1f %10.3f %10.1f'%(i,it/len(group)/1e6,used/max(1,tot)*100,duels/max(1,used)*100,100*win/max(1,used),100*keep/max(1,win)))
 def compare(i,j):
  vals=[]
  for s in p.values():
   if not all('wake:'+str(k)in s for k in modes()):continue
   def arm(k):
    if k<0:return s['loon_min']
    if k==8192:return s['wake:8192']
    return st.mean(s['wake:'+str(a+k)]for a in series)
   vals.append(25*(arm(i)-arm(j)))
  if len(vals)>1:print(i,'vs',j,len(vals),'%+.4f (%.4f)'%(st.mean(vals),st.stdev(vals)/len(vals)**.5))
 for a in [(16,32),(16,0),(48,0),(0,8192),(16,8192),(8192,-1),(16,-1)]:compare(*a)
if __name__=='__main__':diagnostics(sys.argv[1:])
