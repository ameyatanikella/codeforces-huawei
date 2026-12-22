from transfer import *
def sign(a):return (a>1e-8)-(a< -1e-8)
def cor(x,y):
 x=list(x);y=list(y)
 if len(x)<3 or max(x)==min(x)or max(y)==min(y):return 0
 return st.correlation(x,y)
def ranks(x):return [sum(.5 if z==a else z<a for z in x) for a in x]
def evaluate(tags,show=False):
 actual=judged();cases=read(tags)
 names=sorted(set(actual)&set.intersection(*[set(d)for d in cases.values()])-{'dunlin'})
 a=[[25*(float(d[n]['points'])+.0+float(d.get(n+'~',d[n])['points'])-float(d['dunlin']['points'])-float(d['dunlin~']['points']))/2 for n in names]for d in cases.values()]
 y=list(map(actual.__getitem__,names))
 x=[st.mean(r) for r in zip(*a)]
 if show:print('  name  local    CF   leave out 1 corr')
 miss=[]
 for j,n in enumerate(names):
  def rest(u):return u[:j]+u[j+1:]
  miss.append(cor(rest(x),rest(y)))
  if show:print('%17s %+.3f %+.3f %+.2f'%(n,x[j],y[j],miss[-1]))
 u=v=0
 for j in range(len(x)):
  for i in range(j):
   p=sign(x[i]-x[j])*sign(y[i]-y[j])
   u+=p>0;v+=p<0
 i=[j for j in range(len(x))if y[j]>-.35]
 print('+'.join(tags),len(names),'versions,',len(a),'cases. Pearson %.3f, rank %.3f, LOO %.3f to %.3f. ordering %d/%d, excl 2 worst %.3f'%(cor(x,y),cor(ranks(x),ranks(y)),min(miss),max(miss),u,u+v,cor([x[j]for j in i],[y[j]for j in i])))
def calibration(tags):
 data=read(tags);from collections import Counter
 f={}
 for (name,h),r in data.items():
  g=f.setdefault(r['dunlin']['family'],{})
  g[h]=[float(a['points']) for a in r.values()]
 print('families',len(f))
if __name__=='__main__':
 tags=sys.argv[1:]or['lkctl_a','lkctl_b']
 for t in tags:evaluate([t])
 evaluate(tags,True)
