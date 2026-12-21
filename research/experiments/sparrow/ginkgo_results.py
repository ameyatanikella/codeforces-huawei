"""Each randomized block is a single instance. Summarize across blocks,
including direct removals from the complete solver and effects across designs."""
from ginkgo import switches
from release_pairs import *
from math import log
b=Path('bin/sparrow')
def metrics(t,c,k):
 lines=(b/t/(c+'_'+k+'.log')).read_text().splitlines()
 a=[list(map(int,l.split()[1:]))for l in lines if l.startswith('ablate ')]
 m=[list(map(int,l.split()[1:]))for l in lines if l.startswith('metric ')]
 assert len(a)==1 and int(k.partition(':')[2])==a[0][0] and m,(t,c,k,a,m)
 it,ac=map(sum,zip(*m))
 assert it>=ac>0
 return a[0][1],log(it),log(ac)
def summarize(tags):
 src=load(tags);stats=defaultdict(list);controls=[]
 def brief(a):return (st.mean(a),st.stdev(a)/len(a)**.5)
 for (t,c),data in src.items():
  def arm(j):return 'ginkgo:'+str(j)
  assert all(arm(i)in data for i in range(49))
  v=[data[arm(i)]for i in range(49)]
  logs=[metrics(t,c,arm(i))for i in range(49)]
  assert all(logs[i][0]^logs[i+1][0]==65535 for i in range(0,32,2))
  assert logs[32][0]==65535 and all(logs[33+j][0]==65535^(1<<j)for j in range(16))
  controls.append(compare_pair(v[32],data['dunlin_min'])[0])
  for j,name in enumerate(switches):
   on=[k for k in range(32)if logs[k][0]>>j&1]
   assert len(on)==16
   assert all(sum(logs[k][0]>>u&1 for k in on)==8 for u in range(j))
   paired=[[*compare_pair(v[k],v[k^1]),*[100*(x-y)for x,y in zip(logs[k][1:],logs[k^1][1:])]]for k in on]
   direct=compare_pair(v[32],v[33+j])
   stats[name].append((t,c,*map(st.mean,zip(*paired)),*direct))
 print(len(src),'independent cases, all on vs release mean %+.3f SE %.3f'%brief(controls))
 print('Enabled minus disabled    factorial  SE direct  SE  bill   risk quality logWork% logAccept% by panel')
 for key,rows in sorted(stats.items(),key=lambda it:-st.mean(r[2]for r in it[1])):
  x,y,z,w,work,ac,dx,*_=zip(*(r[2:]for r in rows))
  print('%-23s %+.3f %.3f %+.3f %.3f %+.3f %+.3f %+.3f %6.1f %6.1f '%(key,*brief(x),*brief(dx),*map(st.mean,(y,z,w,work,ac)))+' '.join('%+.3f'%st.mean(r[2]for r in rows if r[0]==g)for g in tags))
 with (d/('parts'+str(len(src))+'.csv')).open('w')as f:
  w=csv.writer(f)
  w.writerow('switch panel case score bill risk quality logWork logAccept direct dbill drisk dquality'.split())
  for key,v in stats.items():w.writerows((key,*r)for r in v)
if __name__=='__main__':summarize(sys.argv[1:])
