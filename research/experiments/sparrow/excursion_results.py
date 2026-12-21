"""Time spent away from the best legal record. Rank the actual routes
on identical inputs at a common fraction of the allotted search.
Version labels are used only once all observations are present."""
from predict import *
b=Path('bin/sparrow')
def scan(t,prefix):
 rows=defaultdict(dict);slices=defaultdict(list)
 for row in csv.DictReader((d/(t+'.csv')).open()):
  c,n=row['case'],row['name']
  if not n.startswith(prefix):continue
  data=(b/t/(c+'_'+n+'.log')).read_text().splitlines()
  q=[list(map(float,x.split()[1:]))for x in data if x.startswith('excursion ')]
  record=next(v for v in data if v.startswith('observe ')).split()
  assert len(q)==5 and all(n0>0 and 0<=paid<=n0 and 0<net<=gross+1e-6 and inc>0 and paid==int(paid) and ch>=0 and temp>0 for n0,paid,gross,net,inc,ch,temp in q),(t,c,n,q)
  assert abs(float(row['points'])-float(record[-3]))<1e-6
  y={}
  for j,a in enumerate(q):
   for f,u in zip('live net legal'.split(),a[2:5]):y[f+str(j)]=u/a[0]
   slices[j].append([a[1]/a[0],25*(a[2]-a[4])/a[0],25*(a[3]-a[4])/a[0],a[5]/a[0],a[6]/a[0]])
  for f,j in [('live',2),('net',3),('legal',4)]:y[f]=(q[2][j]+q[3][j])/(q[2][0]+q[3][0])
  y['walk']=float(record[-4]);y['final']=float(record[-3])
  assert 0<y['legal0']<=y['legal1']+1e-6 and y['legal4']<=y['walk']+1e-6
  rows[c][n[len(prefix):]]=y
 assert len(rows)==25 and len({tuple(sorted(x))for x in rows.values()})==1
 print(t,len(slices[0]),'time groups, mean fraction legal, live-record and charged-record per 25, mean log penalty, heat')
 for j,a in slices.items():print(j,*['%+.5f'%st.mean(v)for v in zip(*a)])
 return rows
def analyze(tags,prefix,spans):
 sets=[scan(t,prefix)for t in tags]
 o=order0()
 for l,r in spans:
  keys=list(o)[l:r];y=[o[k]for k in keys]
  assert len(keys)==r-l and all(all(k in c for k in keys)for row in sets for c in row.values())
  print(l+1,r,keys[0],keys[-1])
  print('metric          r  rho   repeat   panels r     pairs   LOO          without final')
  panels=[]
  for row in sets:
   m=defaultdict(list)
   for c in row.values():
    for name in c[keys[0]]:
     z=[c[k][name]for k in keys]
     m[name].append(ranks(z))
     if name in ('live','net','legal','walk','final'):m[name+' score'].append(z)
   panels.append({name:list(map(st.mean,zip(*v)))for name,v in m.items()})
  vals={n:list(map(st.mean,zip(*(q[n]for q in panels))))for n in panels[0]}
  if len(sets)==2:
   keep=list(vals)
   with (d/('excursion_'+prefix+str(r)+'from'+str(l+1)+'.csv')).open('w')as w:
    a=csv.writer(w);a.writerow(['name','official',*keep])
    for i,k in enumerate(keys):a.writerow([k,y[i],*[vals[m][i]for m in keep]])
  for name in ['live','net','legal','walk','final']+['live score','net score','legal score','walk score','final score']+[n+str(i)for i in range(5)for n in ['live','net','legal']]:
   x=vals[name];ps=[q[name]for q in panels];r0,rho,_,lo,hi,pairs,pct=corrs(x,y)
   sep=corr(*ps) if len(ps)==2 else 0
   s=vals['final']
   print('%-12s %+.3f %+.3f %+.3f'%(name,r0,rho,sep),*['%+.3f'%corr(px,y)for px in ps],'%8s %+.3f %+.3f   %+.3f'%(pairs,lo,hi,corr(adjust(x,s),adjust(y,s))if name!='final'else 0))
if __name__=='__main__':analyze(['equalL','equalM'],'equal_',[(22,63),(0,22),(22,51),(51,63)])
