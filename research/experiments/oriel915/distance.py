import collections,csv,math,statistics as st,sys
from pathlib import Path
from bench import B,D,dirs
tag,left,right=sys.argv[1:4]
q=collections.defaultdict(dict)
for r in csv.DictReader(open(D/(tag+'.csv'))):
 if r['status']=='OK':q[r['case']][r['arm']]=r
def compare(c,x,y):
 s,t=q[c][x],q[c][y]
 a,b=[[int(v)-1 for v in (B/tag/(c.replace('/','-')+'_'+k+'.out')).read_text().split()]for k in [x,y]]
 n=len(a);p=[0]*n
 for i,u in enumerate(a):p[u]=i
 old=set(zip(a,a[1:]));new=set(zip(b,b[1:]));chg=len(new-old)
 dist=sum(abs(p[v]-k)for k,v in enumerate(b))/n
 ng=0;bal=set();mx=0;diff=0
 for i,u in enumerate(b):
  bal.symmetric_difference_update({u});bal.symmetric_difference_update({a[i]})
  mx=max(mx,len(bal)//2)
  if bal:diff+=1
  else:ng+=i>0 and b[i-1]!=a[i-1]
 dc=-(int(t['cost'])-int(s['cost']))/int(s['budget'])
 dr=-.002*(float(t['risk'])-float(s['risk']))
 dz=math.log(float(t['score'])/float(s['score']))
 mul=float(s['score'])*25
 return chg/n*100,dist,diff/n*100,mx,dz*mul,(dz-dc-dr)*mul,dc*mul,dr*mul
d=collections.defaultdict(list)
for c in sorted(q):
 if left in q[c] and right in q[c]:
  r=compare(c,left,right);d[c.split('/')[0]].append(r);d['all'].append(r)
  if len(sys.argv)>4 and sys.argv[4] in c:print(c,*['%.2f'%v for v in r])
print('suite n chg% dist gap% mx delta gain cost risk (per 25)')
for k,rows in d.items():print(k,len(rows),*['%.2f'%st.mean(z) for z in zip(*rows)])
