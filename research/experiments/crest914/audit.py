import collections,csv,math,statistics as st,json,sys
tag=sys.argv[1] if len(sys.argv)>1 else 'finalcheck'
prefix='' if tag=='finalcheck' else tag+'_'
from pathlib import Path
d=Path(__file__).resolve().parent
second=tag.startswith('round2')
inputs=Path('bin/stride/crestR2_100' if second else 'bin/stride/crest914_100')
cases=json.loads((inputs/'manifest.json').read_text())['cases']
arms=['base','recurve914','strait914','price914','base:repeat'] if second else ['base','sonar3','soundings','echo914','base:repeat']
raw={(r['case'],r['name']):float(r['points']) for r in csv.DictReader((d/(tag+'.csv')).open())}
assert len(raw)==500
records=[]
with (d/(prefix+'verified.csv')).open('w') as f:
 w=csv.writer(f)
 w.writerow(['case','candidate','points','baseline_mean','delta','quality_delta','cost_delta','risk_delta','new_links_vs_first'])
 for case in cases:
  k=case['id'];tokens=iter((inputs/(k+'.in')).read_bytes().split())
  n,l,b=[int(next(tokens)) for _ in range(3)]
  q,o,p,c=zip(*[(float(next(tokens)),int(next(tokens)),int(next(tokens)),int(next(tokens))) for _ in range(n)])
  S=[next(tokens) for _ in range(n*n)];R=[next(tokens) for _ in range(n*n)]
  edges=[(int(next(tokens))-1,int(next(tokens))-1)for _ in range(int(next(tokens)))]
  windows=[(int(next(tokens)),int(next(tokens))) for _ in range(n)]
  assert next(tokens,None)==None
  terms=[];links=[];scores=[]
  for j,a in enumerate(arms):
   order=[v-1 for v in map(int,Path('bin/crest914/'+tag+'_'+k+'_'+str(j)+'.out').read_text().split())]
   assert sorted(order)==list(range(n))
   pos=[0]*n;cost=0;ctx=l
   for h,u in enumerate(order,1):
    pos[u]=h;assert windows[u][0]<=h<=windows[u][1]
    cost+=p[u]*ctx+c[u]*o[u];ctx+=o[u]
   assert cost<=b and all(pos[u]<pos[v] for u,v in edges)
   arcs={u*n+v for u,v in zip(order,order[1:])}
   ge=math.fsum(float(S[i]) for i in arcs);ri=math.fsum(float(R[i]) for i in arcs)
   Q=math.fsum(q)
   z=[math.log(100*(Q+ge)/(Q+100*(n-1))),-cost/b,-.002*ri]
   points=math.exp(sum(z));assert abs(points-raw[k,a])<1e-9
   scores.append(points);terms.append(z);links.append(arcs)
  for j,a in enumerate(arms[1:],1):
   refs=[0,4] if j!=4 else [0]
   parts=[0.]*3
   for h in refs:
    delta=scores[j]-scores[h]
    factor=(delta/math.log1p(delta/scores[h]) if delta else scores[h])/len(refs)
    for t in range(3):parts[t]+=(terms[j][t]-terms[h][t])*factor
   ref=st.mean(scores[h] for h in refs);change=scores[j]-ref
   assert abs(sum(parts)-change)<1e-10
   records.append([k,a,scores[j],ref,change,*parts,len(links[j]-links[0])])
   w.writerow(records[-1])
with (d/(prefix+'heldout.csv')).open('w') as f:
 w=csv.writer(f);w.writerow(['candidate','valid','wins','ties','losses','delta25','se25','quality25','cost25','risk25','mean_changed_links','s0','s1','s2','s3'])
 for a in arms[1:]:
  rows=[r for r in records if r[1]==a];delta=[r[4] for r in rows]
  groups=collections.defaultdict(list)
  for r in rows:groups[r[0][:3]].append(r[4])
  sd=5*st.stdev(st.mean(g) for g in groups.values())
  result=[a,len(rows),sum(v>1e-8 for v in delta),sum(abs(v)<=1e-8 for v in delta),sum(v< -1e-8 for v in delta),*[round(z,5) for z in [sum(delta)/4,sd,*[sum(r[j] for r in rows)/4 for j in range(5,8)],st.mean(r[8] for r in rows),*[sum(r[4] for r in rows if int(r[0][6])==j) for j in range(4)]]]]
  w.writerow(result);print(*result)
