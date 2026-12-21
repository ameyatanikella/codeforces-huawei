from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 q=defaultdict(dict);checks=0
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   c,n,s=r['case'],r['name'],float(r['points'])
   assert s>0
   if not n.startswith('spillway:'):continue
   m=int(n.split(':')[1])
   f=b/t/(c+'_'+n+'.log')
   ln=next(l for l in f.read_text().splitlines()if l.startswith('spillway '))
   it,ac,calls,rec,moves,update,hist,seen,spent,gain=map(float,ln.split()[1:])
   assert it>ac>0 and rec<=calls and min(calls,moves)>=max(update,hist,rec)
   if m&8192:assert moves==seen
   checks+=int(seen)
   q[t,c][m&8191]=[s*25,100*math.log(it),100*math.log(ac),calls,rec,moves,update,hist,spent*100/float(r['time']),gain*25]
 modes=sorted(next(iter(q.values())))
 assert all(sorted(g)==modes for g in q.values())
 print(len(q),'cases',len(modes),'modes',checks,'intermediate verified improvements')
 print('mode gain SE W/L log steps log accepted calls records moves restarts updated time% direct gain')
 for m in modes:
  x,y,z=map(list,zip(*[[u-v for u,v in zip(g[m][:3],g[0][:3])]for g in q.values()]))
  print('%5d %+.4f %.4f %2d/%2d %+.2f %+.2f'%(m,st.mean(x),st.stdev(x)/len(x)**.5,sum(t>1.e-7 for t in x),sum(t< -1.e-7 for t in x),st.mean(y),st.mean(z)),
    *['%.3f'%st.mean(g[m][j]for g in q.values()) for j in range(3,10)])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','spoonbill_min'])
if __name__=='__main__':analyze(sys.argv[1:])
