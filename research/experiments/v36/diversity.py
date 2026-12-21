import os,csv,math,sys,itertools,statistics as st,collections as co
from pathlib import Path
root=Path(os.environ['D'])
def diversity(p,q):
 n=len(p)
 m={a:i for i,a in enumerate(p)}
 d=[m[a] for a in q]
 cuts=sum(max(d[:i+1])==i for i in range(n-1))
 s=sum(abs(a-i) for i,a in enumerate(d))/n
 f=sum(b==a+1 for a,b in zip(d,d[1:]))
 blocks=[];l=1
 for i in range(n):
  if i==n-1 or d[i+1]!=d[i]+1:blocks.append(l);l=0
  l+=1
 return [(n-1-f)/(n-1),s,cuts,max(blocks)]
def summarize(file):
 rows=co.defaultdict(list)
 for r in csv.DictReader(open(file+'.csv')):
  if r['arm'].startswith('v27b'):
   p=(root/file/(r['file']+'_'+r['arm']+'.out')).read_text().split()
   rows[r['file']].append([float(r['points']),p])
 return rows
if __name__=='__main__':
 results=[];z=co.defaultdict(list)
 for name in sys.argv[1:]:
  rows=summarize(name)
  for f,r in rows.items():
   if len(r)<8:continue
   v=[a for a,b in r];g=[(a,b) for a,b in itertools.combinations(v,2)]
   cut=[diversity(x[1],y[1]) for x,y in itertools.combinations(r,2)]
   zz=[st.mean(v),max(v),min(v),max(v)-st.mean(v),st.mean(abs(a-b)/2 for a,b in g),st.pstdev(v),*map(st.mean,zip(*cut))]
   results.append([name,f,*zz]);z[name].append(zz)
   if name=='seeds':print(f.split('_')[1],*[round(u,3) for u in zz[3:]])
 for name,v in z.items():
  print(name,len(v),'avg8, max8, min8, delta8, delta2, SD, edge difference, distance, common cuts, max block')
  print(*[round(sum(t) if i<5 else st.mean(t),4)for i,t in enumerate(zip(*v))])
 with open('diversity.csv','w')as f:
  w=csv.writer(f);w.writerow('suite file mean max min best8 best2 sd diff distance cuts block'.split());w.writerows(results)
