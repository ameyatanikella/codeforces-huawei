from pathlib import Path
import csv,statistics as st,collections,sys,math
d=Path(__file__).parent;b=Path('bin/sparrow')
tag=sys.argv[1]
g=Path(sys.argv[2] if len(sys.argv)>2 else 'bin/stride/crestR3_100')
data=collections.defaultdict(dict)
for row in csv.DictReader((d/(tag+'.csv')).open()):
 data[row['case']][row['name']]=row
def edges(p):return set(zip(p,p[1:]))
by=collections.defaultdict(list)
for p,arms in data.items():
 if not {'spinnaker','spinnaker:r','spinnaker@8'}<=arms.keys():continue
 a='spinnaker';r='spinnaker:r';t='spinnaker@24' if 'spinnaker@24'in arms else 'spinnaker@8'
 routes={n:list(map(int,(b/tag/(p+'_'+n+'.out')).read_text().split())) for n in arms}
 rank=sorted(arms,key=lambda n:-float(arms[n]['points']))
 x=routes[a];n=len(x);e=edges(x)
 f=open(g/(p+'.in'));next(f)
 q=sum(float(next(f).split()[0])for _ in range(n))
 for _ in range(2*n):next(f)
 m=int(next(f))
 for _ in range(m):next(f)
 wd=[tuple(map(int,next(f).split()))for _ in range(n)]
 def score(k):return float(arms[k]['points'])
 def overlap(k):return len(e&edges(routes[k]))/(n-1)
 def move(k):
  inv={x:i for i,x in enumerate(routes[k])}
  return sum(abs(inv[u]-i)for i,u in enumerate(x))/n
 def inv(k):return {a:i for i,a in enumerate(routes[k])}
 def parts(k):
  s=arms[k]
  return math.log(float(s['gain'])+q),-.002*float(s['risk']),-float(s['cost'])/float(s['budget'])
 diff=[(x-y)*score(a)for x,y in zip(parts(t),parts(a))]
 mid=sum((score(a),score(r)))/2
 common=e.intersection(*(edges(routes[k])for k in arms))
 by[p[1:3]].append([m/n,st.mean(v-u for u,v in wd)/n,sum(i==wd[u-1][0]or i==wd[u-1][1]for i,u in enumerate(x,1))/n,overlap(r),len(common)/n,move(r),score(t)-mid,score(rank[0])-mid,*diff])
print('F   m/n   W   tight agree core shift  gain   max     dG     dR    dC')
for k in sorted(by):print(k,*[('%5.2f' if i<6 else '%6.3f')%st.mean(j)for i,j in enumerate(zip(*by[k]))])
