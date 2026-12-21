"""Check whether high-scoring versions preserve particular route
structures more than others. Each case uses four fixed controls."""
from predict import *
b=Path('bin/sparrow')
refs=['dunlin_min','spinnaker','v38_original','v36d']
def geom(tag,keys):
 data=defaultdict(dict)
 for r in csv.DictReader((d/(tag+'.csv')).open()):
  k=r['name'];assert float(r['points'])>0
  data[r['case']][k]=float(r['points'])
 assert len(data)==25
 cases={}
 for case,x in data.items():
  n=int(case.split('_N')[-1])
  def assignment(k):
   p=list(map(int,(b/tag/(case+'_'+k+'.out')).read_text().split()))
   p=[i-1 for i in p]
   assert len(p)==n and len(set(p))==n and min(p)==0 and max(p)==n-1
   idx=[0]*n
   for i,v in enumerate(p):idx[v]=i
   return set(a*512+b for a,b in zip(p,p[1:])),idx
  ctrl=[assignment(k)for k in refs]
  common=set.intersection(*(u for u,v in ctrl))
  g={}
  for k in keys:
   name=('observe_'+k if tag.startswith('observe')else k+'_min')
   assert name in x,(name,tag)
   a,i=assignment(name)
   arc=[len(a&h)/(n-1)for h,j in ctrl]
   rank=[-sum(abs(r-s)for r,s in zip(i,j))/(n*n)for h,j in ctrl]
   oa=sum(arc[1:])/3;op=sum(rank[1:])/3
   core=len(a&common)/max(1,len(common))
   g[k]=[x[name],arc[0]-oa,rank[0]-op,arc[0],oa,rank[0],op,core]
  cases[tag,case]=g
 return cases
def analyze(tags,ends=None):
 o=order0();keys0=list(o)
 spans=[(22,51),(51,63),(22,63)] if not ends else [(22,51),(51,63),(63,75),(22,75)]
 keys=[k for k in keys0[22:max(t for _,t in spans)]if k!='dunlin']
 assert len(o)>=max(t for _,t in spans)
 names=['score','edge shift','place shift','edges Dunlin','edges older','place Dunlin','place older','common']
 vals={q:v for tag in tags for q,v in geom(tag,keys).items()}
 groups=[tags[i:i+2]for i in range(0,len(tags),2)]
 print('local',len(vals),'cases',len(keys),'candidate programs',groups)
 def means(g):
  r=[v for q,v in vals.items()if q[0]in g]
  return {k:list(map(st.mean,zip(*(v[k]for v in r))))for k in keys}
 data=[means(g)for g in groups];pool=means(tags)
 with (d/('geometry'+str(len(vals))+'_'+str(len(keys))+'.csv')).open('w')as f:
  out=csv.writer(f);out.writerow(['name','official',*names])
  for k in keys:out.writerow([k,o[k],*pool[k]])
 for l,r in spans:
  subset=[k for k in keys0[l:r]if k in keys]
  y=[o[k]for k in subset];score=[pool[k][0]for k in subset]
  print('group',len(y),subset[0],subset[-1])
  print('measure         r      rho    r|score  pair  agreement   r by pair of panels')
  def col(table,j):return [table[k][j]for k in subset]
  for j,nm in enumerate(names):
   v=col(pool,j)
   tests=[col(t,j)for t in data]
   independent=st.mean(corr(a,b)for a,b in combinations(tests,2)) if len(tests)>1 else 0
   print('%-12s %+.3f %+.3f %+.3f %8s  %+.3f'%(nm,corr(v,y),corr(ranks(v),ranks(y)),corr(adjust(v,score),adjust(y,score)) if j else 0,'%d/%d'%concord(v,y),independent),*['%+.3f'%corr(x,y)for x in tests])
if __name__=='__main__':
 if sys.argv[1:]:analyze(sys.argv[1:],True)
 else:analyze('bondC bondL resinA resinH quarryW quarryA'.split())
