import sys,csv,math,statistics as st,collections
from pathlib import Path
d=Path(__file__).parent
b=Path('bin/sparrow')
def data(tag,x,y):
 tmp=collections.defaultdict(dict)
 for r in csv.DictReader(open(d/(tag+'.csv'))):tmp[r['name']][r['case']]=r
 for c in sorted(tmp[x]):
  if c not in tmp[y]:continue
  a,z=tmp[x][c],tmp[y][c]
  read=lambda t:[int(k)-1 for k in (b/tag/(c+'_'+t+'.out')).read_text().split()]
  u,v=read(x),read(y)
  n=len(u);idx={h:i for i,h in enumerate(v)}
  succ=lambda w:{a:r for a,r in zip(w,w[1:]+[-1])}
  score=lambda w:float(w['points']);p,q=score(a),score(z)
  if p<=0 or q<=0:continue
  m=(p+q)*.5
  bill=m*(int(a['cost'])-int(z['cost']))/int(a['budget'])
  risk=m*.002*(float(a['risk'])-float(z['risk']))
  gain=q-p-risk-bill
  F,G=succ(u),succ(v)
  k=sum(F[x]!=G[x]for x in u)
  hops=[abs(i-idx[x])for i,x in enumerate(u)]
  # Count the number of directed alternating cycles that exchange successors.
  F[n],G[n]=u[0],v[0];w={v:k for k,v in F.items()}
  a={i:w[G[i]] for i in range(n+1)};sizes=[]
  while a:
   i=next(iter(a));m=0
   while i in a:i=a.pop(i);m+=1
   if m>1:sizes.append(m)
  yield c,(q-p,gain,risk,bill,k/n,st.mean(hops)/n,max(hops)/n,len(sizes),max(sizes+[0])/max(k,1))
def report(tag,x,y,summary=False):
 cases=collections.defaultdict(list)
 for c,z in data(tag,x,y):cases[c[:3]].append(z)
 print(x,y,' pts gain risk bill arcs shift far cycles largest')
 for g in ([] if summary else sorted(cases))+['all']:
  rows=cases[g] if g!='all' else sum(cases.values(),[])
  print(g,*[f'{st.mean(col)*(25 if g=="all" and j<4 else 1):+.3f}'for j,col in enumerate(zip(*rows))])
if __name__=='__main__':report(*sys.argv[1:])
