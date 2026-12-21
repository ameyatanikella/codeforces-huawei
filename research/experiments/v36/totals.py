import sys,os,csv,statistics as st,collections as co
from pathlib import Path
d=co.defaultdict(dict); times=co.defaultdict(dict)
root=Path(os.environ['D'])
for name in sys.argv[1:]:
 for p in sorted((root/name).glob('*.err')):
  if not '_N' in str(p):continue
  k,a=p.name[:-4].split('_N')[1].split('_',1)
  if int(k)<200:continue
  if a=='timing':
   for ix,line in enumerate(p.read_text().split('TIMING ')[1:]):
    g=line.splitlines()
    m,c=map(float,g[0].split());q={int(v):[int(n)*int(b)/int(f)/1e6,int(b),int(n)/int(f)]for v,n,f,b in (t.split()for t in g[1:])}
    times[p.stem][ix]=q
   continue
  for l in p.read_text().splitlines():
   if l.startswith('LOOP '):
    it,acc,ci,cc,hit,tm=map(float,l.split()[1:])
    d[a][p.stem[:-len(a)]]=[it/tm,acc/tm,ci/tm,cc/tm,hit/tm,tm]
for a,v in sorted(d.items()):
 keys=v.keys()&d['stages'].keys()
 print(a,len(v),'it/acc/roots/chain/wins per s, time(s)',*[round(st.mean(u),3)for u in zip(*v.values())])
 if keys:print('paired %',*[round(100*(st.mean(v[k][i]/d['stages'][k][i]for k in keys if d['stages'][k][i])-1),2)for i in range(6)])
if times:
 methods='prop quick fan braid four heat delta prec move block chain winupd windel rerank pair coal bad lift best rebuild deep'.split()
 print(len(times),'name: ms by quarter calls avg ns (nested)')
 for j,a in enumerate(methods):
  z=[v for v in times.values()if len(v)==4 and j in v[3]]
  if not z:continue
  u=[0]+[st.mean(v[i][j][0] if j in v[i] else 0. for v in z) for i in range(4)]
  print(a,*[round(y-x,2) for x,y in zip(u,u[1:])],round(u[-1]),*(round(st.mean(v[3][j][i]for v in z))for i in [1,2]))
