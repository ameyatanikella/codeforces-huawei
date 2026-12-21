from pathlib import Path
import sys,statistics as st,csv,collections as co,random,math
rows=list(csv.DictReader(open(sys.argv[1])))
vs=co.defaultdict(dict);obs=co.defaultdict(dict)
for r in csv.DictReader(open('../../results/official_results.csv')):
 obs[r['version']][int(r['test'])]=float(r['points'])
for r in rows:
 v=r['arm'];k=(r['family'],int(r['file'].split('_')[1]),r['seed'])
 assert k not in vs[v] and r['valid']=='1'
 vs[v][k]=r
g=random.Random(15649071)
for v in vs:
 if v=='v20':continue
 keys=sorted(vs[v].keys()&vs['v20'].keys())
 dif=co.defaultdict(list);terms=[[],[],[]]
 with open((sys.argv[2]+'_' if len(sys.argv)>2 else '')+'paired_'+v+'.csv','w') as f:
  w=csv.writer(f);w.writerow('suite scenario seed control candidate delta anchored_delta dlog_quality dlog_cost dlog_risk'.split())
  for k in keys:
   a,b=[vs[x][k] for x in ['v20',v]]
   x,y=[float(p['points']) for p in (a,b)]
   z=obs['v20'][k[1]]*(y/x-1);dif[k[1]].append(z)
   cost=(int(a['cost'])-int(b['cost']))/int(a['B'])
   risk=.002*(float(a['E'])-float(b['E']))
   q=math.log(y/x)-cost-risk
   for t,dt in zip(terms,[q,cost,risk]):t.append(obs['v20'][k[1]]*dt)
   w.writerow([*k,x,y,y-x,z,q,cost,risk])
 data=[x for g0 in dif.values() for x in g0]
 if len(dif)<25:continue
 med=[st.mean(p) for p in dif.values()]
 boot=sorted(sum(sum(g.choices(d,k=len(d)))/len(d) for d in dif.values()) for i in range(10000))
 print(v,len(data),'delta %.4f [%.4f, %.4f] by seed, [%.4f, %.4f] scenario sensitivity'%(sum(med),boot[250],boot[9750],sum(med)-2.064*5*st.stdev(med),sum(med)+2.064*5*st.stdev(med)))
 print('anchor %.4f; log components Q,C,E'%(sum(obs['v20'].values())+sum(med)),*[round(25*st.mean(x),4) for x in terms])
 print('w/l/t',sum(x>1e-8 for x in data),sum(x< -1e-8 for x in data),sum(abs(x)<=1e-8 for x in data))
 for fam in sorted({k[0] for k in keys}):
  print(fam,*[round(sum(float(vs[arm][k]['points']) for k in keys if k[0]==fam)/len({k[2] for k in keys}),4) for arm in ('v20',v)])
