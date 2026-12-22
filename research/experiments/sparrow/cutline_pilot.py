from workshop import *
from both import csv,st,defaultdict
def report(t):
 v=defaultdict(list);g=[];a=[];e=[];j=[]
 for row in csv.DictReader(open(d/(t+'.csv'))):
  n=row['name'];c=row['case'];p=float(row['points']);assert p>0
  if n!='cutline':continue
  best=p
  for r in (b/t/(c+'_'+n+'.log')).read_text().splitlines():
   if r.startswith('cutline '):
    _,cnt,age,end,last=r.split()
    assert abs(float(end)-p)<1e-5,(p,end)
    a.append(int(age));e.append((float(end)-float(last))*25)
   if r.startswith('line '):
    x,sz,k,paths,legal,impr,q,w=r.split()
    q=float(q);w=float(w);best=max(w,best)
    v[int(sz)].append([int(k),int(paths),int(legal),int(impr),max(0.,q-p)*25,max(0.,w-p)*25])
   if r.startswith('offline '):j.append(float(r.split()[1]))
  g.append((best-p)*25)
 print('age median',st.median(a),'offline',round(st.mean(j),4),'postlift',round(st.median(e),4))
 print('span N attempts paths legal improved nominal actual (mean for last two)')
 for l,m in sorted(v.items()):print(l,len(m),*(sum(z)for z in list(zip(*m))[:4]),*(round(st.mean(z),5)for z in list(zip(*m))[4:]))
 print('hindsight total %.6f +/-%f, improved %d of %d max %.4f'%(st.mean(g),st.stdev(g)/len(g)**.5,sum(x>1e-7 for x in g),len(g),max(g)))
if __name__=='__main__':
 trial('cutlinePost','clearing',1,['cutline'],3.39,4779183)
 report('cutlinePost')
