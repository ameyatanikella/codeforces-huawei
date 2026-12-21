"""Measure observable throughput, sustained displacement and improvement
of the *incumbent*. Use no contest information during any solver run."""
from predict import *
b=Path('bin/sparrow')
def collect(tags,prefix='observe_'):
 groups={}
 for tag in tags:
  h=defaultdict(dict)
  fixed=prefix=='equal_'
  if fixed:target={r.split()[0]:int(r.split()[1])for r in (b/(tag+'.plan')).read_text().splitlines()}
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   nm=r['name'];c=r['case'];p=float(r['points'])
   if not nm.startswith(prefix):continue
   path=b/tag/(c+'_'+nm+'.log')
   z=next(l for l in path.read_text().splitlines() if l.startswith('observe ')).split()[1:]
   n,count,pro,ac,turn,rise,valid,last,gap,changed,heat,seed,A,B,C,D,E,walk,end,t0,t1=map(float,z)
   assert p>0 and abs(p-end)<1e-6 and last<=count and valid<=count and count*8192==pro and ac>0,(nm,c,z,p)
   assert 0<=seed<=A<=B<=C<=D<=E<=walk<=end,(nm,c,z)
   if fixed:assert walk==end and pro==target[c],(nm,c,pro,target[c],walk,end)
   h[c][nm[len(prefix):]]=dict(steps=math.log(pro/n),accepted=math.log(ac/n),changed=math.log(max(1,turn)/n),
    persistence=turn/ac,active=changed,improvements=math.log(1+rise),updates=rise/count,valid=valid/count,last=last/count,
    deficit=gap,temperature=heat,initms=t0*1000,early=A*25,third=B*25,middle=C*25,late=E*25,walk=walk*25,finish=end*25,
    start_gain=(A-seed)*25,post_start=(end-A)*25,second_half=(end-C)*25,endgame=(end-E)*25,polish=(end-walk)*25)
  assert len(h)==25 and len({len(v)for v in h.values()})==1
  groups[tag]=h
 return groups
def summarize(tags,start,end,check=False):
 groups=collect(tags);order=order0();keys=list(order)[start:end]
 cases=sum([list(v.values())for v in groups.values()],[])
 ex=next(iter(cases[0].values()));n=len(cases)*len(cases[0])
 print('observed',*tags,n,'valid profiles')
 if check:return
 assert len(order)>=end and all(set(keys)<=x.keys()for x in cases)
 cols={name:[st.mean(x[k][name]for x in cases)for k in keys] for name in ex}
 y=[order[k]for k in keys]
 for tag in ['steps','accepted','changed','persistence','improvements','temperature','early','finish','second_half','polish']:
  print('%-14s %+.3f'% (tag,corr(cols[tag],y)),end='  ')
 print()
 if start!=0:return
 cohorts=[('dev',0,22),('eval',22,51),('new',51,63)]
 fits={}
 print('              dev    eval     new     all      replicability by panel eval   new')
 def cc(x,m,n):return corr(y[m:n],x[m:n])
 for name,x in cols.items():
  fits[name]=[cc(x,m,n)for _,m,n in cohorts]
  q=[[st.mean(c[k][name]for c in v.values())for k in keys]for v in groups.values()]
  rel=[corr(q[0][m:n],q[1][m:n])for _,m,n in cohorts[1:]]
  print('%-14s'%name,*['%+.3f'%v for v in fits[name]+[corr(x,y)]+rel])
 pick=max(['steps','accepted','changed','persistence','improvements','temperature','early','second_half','polish'],key=lambda k:abs(fits[k][0]))
 sign=1 if fits[pick][0]>=0 else -1
 print('selection',pick,sign)
 for name in [pick,'changed','steps','finish']:
  for which,m,n in cohorts:
   x=[(sign if name==pick else 1)*w for w in cols[name][m:n]];t=y[m:n];a,j=concord(x,t)
   print('%s %s r%+.3f rho%+.3f %d/%d'%(name,which,corr(x,t),corr(ranks(x),ranks(t)),a,j))
 with (d/('progress'+str(end)+'.csv')).open('w')as f:
  out=csv.writer(f);out.writerow(['version','points']+list(cols))
  for j,k in enumerate(keys):out.writerow([k,y[j]]+[v[j]for v in cols.values()])
if __name__=='__main__':
 tags=sys.argv[1:]or ['observeL','observeM']
 summarize(tags,0,63,check=len(tags)<2 or len(order0())<63)
