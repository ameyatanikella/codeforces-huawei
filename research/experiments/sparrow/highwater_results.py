from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 q=defaultdict(dict)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   c,n,s=r['case'],r['name'],float(r['points'])
   assert s>0
   if not n.startswith('highwater:'):continue
   f=b/t/(c+'_'+n+'.log')
   ln=next(l for l in f.read_text().splitlines()if l.startswith('highwater '))
   it,ac,*v=map(float,ln.split()[1:])
   assert len(v)==36 and it>ac>0
   q[t,c][int(n.split(':')[1])&8191]=(s*25,100*math.log(it),100*math.log(ac),v)
 modes=sorted(next(iter(q.values())))
 assert all(sorted(g)==modes for g in q.values())
 print(len(q),'cases',len(modes),'modes')
 print('control phase | raw deficit | adjusted | positive part | fractions above .25,1,2')
 for j in range(0,36,9):
  r=[g[0][3][j+1:j+7]for g in q.values() if g[0][3][j]]
  if r:print(j//9,len(r),*['%.3f'%st.mean(h)for h in zip(*r)])
 print('mode gain SE W/L log steps log accepted mean rate (4) mean cap (4)')
 for m in modes:
  x,y,z=map(list,zip(*[[u-v for u,v in zip(g[m][:3],g[0][:3])]for g in q.values()]))
  def mean(k):
   a=[g[m][3][k]for g in q.values() if g[m][3][k//9*9]]
   return st.mean(a) if a else 0.
  print('%5d %+.4f %.4f %2d/%2d %+.2f %+.2f'%(m,st.mean(x),st.stdev(x)/len(x)**.5,sum(t>1.e-7 for t in x),sum(t< -1.e-7 for t in x),st.mean(y),st.mean(z)),
    *['%.2f'%mean(j*9+i)for i in (7,8)for j in range(4)])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','spoonbill_min'])
if __name__=='__main__':analyze(sys.argv[1:])
