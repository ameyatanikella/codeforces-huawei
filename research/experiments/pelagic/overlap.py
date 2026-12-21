from pathlib import Path
import sys,csv,json,statistics as st,itertools
from collections import defaultdict
d=Path(__file__).parent
cases=defaultdict(list)
for name,arm,bench in [('fuse','azimuthx','locked'),('finish','harborx','helix'),('quote','atlasx','helix'),('prune','streamx','helix'),('cycle','clipperx','coast'),('chunks','ketchx','coast'),('dual','tern','coast')]:
 p=d/(name+'.csv')
 if not p.exists():continue
 meta={r['id']:r for r in json.load(open('bin/stride/'+bench+'100/manifest.json'))['cases']}
 result=defaultdict(list)
 for r in csv.DictReader(p.open()):
  if r['arm'] in ['v36d','v38_original']:continue
  i=int(r['case'])
  choices=list((Path('bin')/arm).glob(f'p{i:02}_s*_N*_'+r['rep']+'.out'))
  if len(choices)!=1:continue
  path=choices[0]
  inst=meta[path.stem.rsplit('_',1)[0]]
  order=list(map(int,path.read_text().split()))
  arcs=set(zip(order,order[1:]))
  pos=[0]*len(order)
  for j,v in enumerate(order):pos[v-1]=j
  result[i].append((float(r['score']),arcs,pos,inst))
 for i,seq in result.items():
  if len(seq)<4:continue
  matches=[];gaps=[]
  for (p,a,x,t),(q,b,y,u) in itertools.combinations(seq,2):
   matches.append(len(a&b)/len(a))
   gaps.append(st.mean(abs(k-l) for k,l in zip(x,y)))
  pts=[x[0] for x in seq]
  cases[i].append([t['n'],t['arcs']/t['n'],t['mean_span'],st.mean(matches)*100,st.mean(gaps),st.stdev(pts),max(pts)-st.mean(pts)])
print('case n arcs/n span overlap gap sd margin')
for i,rows in sorted(cases.items(),key=lambda x:-st.mean(r[6] for r in x[1])):
 print(i,*[round(st.mean(c),1 if k<5 else 3) for k,c in enumerate(zip(*rows))])
