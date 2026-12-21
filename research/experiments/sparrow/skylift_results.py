from release_pairs import *
b=Path('bin/sparrow')
def report(tags):
 raw=defaultdict(dict)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   n,c,s=r['name'],r['case'],float(r['points']);assert s>0
   if not n.startswith('skylift:'):continue
   lines=(b/t/(c+'_'+n+'.log')).read_text().splitlines()
   data=next((l for l in lines if l.startswith('skylift ')),None)
   if not data:continue
   k=int(n.split(':')[1])
   it,win,gain,total,used=map(float,data.split()[1:])
   assert it>=win>=0 and total>=-1.e-7
   raw[t,c][k]=[s*25,it,win,gain*25,total*25,used]
 modes=sorted(next(iter(raw.values())))
 assert all(sorted(z)==modes for z in raw.values())
 print(len(raw),'cases',len(modes),'modes',int(sum(r[1]for g in raw.values()for r in g.values())),'verified solves')
 print('mode mean SE W/L calls improved direct combined time')
 for m in modes:
  v=[g[m][0]-g[0][0]for g in raw.values()]
  print('%4d %+.4f %.4f %2d/%2d'%(m,st.mean(v),st.stdev(v)/len(v)**.5,sum(x>1e-7 for x in v),sum(x< -1e-7 for x in v)), *['%.4f'%st.mean(g[m][j]for g in raw.values())for j in range(1,6)])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','gallinule_min','skylift:0'])
if __name__=='__main__':report(sys.argv[1:])
