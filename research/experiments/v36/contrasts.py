"""Robust and raw local contrasts with clustered standard errors. Python stdlib."""
from designb import *
import collections as co,statistics as st,math
D=Path(os.environ['D'])
def vec(r):
 w=r[len(root):]
 return [int(d)-1 for d in w]
def reverse(r):return root+''.join(str(1-x) for x in vec(r))
def logs(f,k,t):
 d={}
 for l in (D/f/(k+'_'+t+'.err')).read_text().splitlines():
  y=l.split()
  if y and y[0]in ['NET','LOOP','SCAN']:d[y[0]]=list(map(float,y[1:]))
 return d
def diff(a,b):
 x=float(a['points']);y=float(b['points']);d=x-y
 if min(x,y)<=0:return [25*d,0.,0.,0.]
 v=d/math.log1p(d/y)if d else x
 c=(int(b['cost'])-int(a['cost']))*v/int(b['B'])
 e=.002*(float(b['E'])-float(a['E']))*v
 return [25*z for z in (d,d-e-c,c,e)]
def extra(f,k,t,r):
 l=logs(f,k,t);score=float(r['points'])
 p,a,h,tick=l.get('LOOP',[0]*6)[0],0.,0.,0.
 if 'LOOP'in l:
  i,ok,root0,chain,hit,total=l['LOOP']
  a=math.log(1+i/total);h=math.log(1+chain/total);tick=math.log(1+hit/total)
 dp=l['NET'][-2]-l['NET'][-3] if 'NET' in l else 0
 beam=l['SCAN'][-1]-l['SCAN'][-2] if 'SCAN' in l else 0
 return [25*(score-dp-beam),25*dp,25*beam,100*a,100*h,100*tick]
def take(f):
 data=co.defaultdict(dict)
 for r in csv.DictReader(open(f+'.csv')):data[r['file']][r['arm']]=r
 print('input groups',len(data),'zeros',sum(r['valid']=='0' for group in data.values()for r in group.values()))
 out=[]
 for k,rs in data.items():
  if len(rs)!=21:continue
  c=rs[root+middle];block=k.split('_')[1] if '_N'in k else k.split('_')[0]
  stats=[diff(rs[x],rs['v27b'])[0]for x in ['v20','v36','counter',root+middle]]
  for a,v in rs.items():
   if not a.startswith(root)or a==root+middle:continue
   b=reverse(a)
   if a>b:continue
   t=rs[b]
   # With zero scores, retain the difference and do not ascribe improvement to a term.
   y=diff(v,t)+[x-z for x,z in zip(extra(f,k,a,v),extra(f,k,b,t))]
   e=.5*(diff(v,c)[0]+diff(t,c)[0])
   out.append((k,block,vec(a),[z*.5 for z in y],e,stats))
 return out
def inverse(mat):
 n=len(mat)
 a=[v[:]+[float(i==j)for j in range(n)]for i,v in enumerate(mat)]
 for i in range(n):
  z=a[i][i]
  if z<1.e-10:raise ValueError('singular response matrix')
  a[i]=[x/z for x in a[i]]
  for j in range(n):
   if i!=j:
    z=a[j][i];a[j]=[x-z*y for x,y in zip(a[j],a[i])]
 return [t[n:]for t in a]
def dot(x,y):return sum(a*b for a,b in zip(x,y))
def reg(A,even=False,robust=False):
 n=len(names);m=1 if even else len(A[0][3])
 X=[[abs(v)for v in a[2]] if even else a[2]for a in A]
 Y=[[a[4]]if even else a[3]for a in A]
 keys=[[i for i,x in enumerate(h)if x]for h in X]
 weights=[1.]*len(A)
 for epoch in range(5 if robust else 1):
  h=[[0.]*n for _ in range(n)];s=[[0.]*n for _ in range(m)]
  for x,y,q,w in zip(X,Y,keys,weights):
   for i in q:
    p=w*x[i];r=h[i]
    for j in q:r[j]+=p*x[j]
    for j,v in enumerate(y):s[j][i]+=p*v
  for i,r in enumerate(h):r[i]+=1.
  inv=inverse(h)
  coef=[[dot(row,col)for row in inv]for col in s]
  err=[y[0]-dot(coef[0],x)for x,y in zip(X,Y)]
  if epoch==0:cut=max(.096,st.median(map(abs,err))*2.55)
  if robust and epoch<4:weights=[min(1.,cut/(abs(e)+1.e-10))for e in err]
 drift=co.defaultdict(lambda:[0.]*n)
 for row,e,w in zip(A,err,weights):
  z=drift[row[1]]
  for j,x in enumerate(row[2]):z[j]+=w*e*(abs(x) if even else x)
 se=[math.sqrt(sum(dot(v,t)**2 for t in drift.values())*(len(drift)/max(1,len(drift)-1)))for v in inv]
 return list(zip(*coef)),se
def section(A,title,full=True):
 center=[st.mean(v)for v in zip(*(r[-1]for r in A))]
 print(title,'instances',len(A)//8,'pairs',len(A),'blocks',len({r[1]for r in A}),'center v20 v36 counter growing vs v27b',*[round(v,4)for v in center],'mean pair delta',round(st.mean(r[4]for r in A),4))
 a,se=reg(A);b,sb=reg(A,robust=True);c,sc=reg(A,even=True,robust=True)
 print('name | raw SE | robust SE | even SE | quality cost risk pre DP beam it% chain% success%')
 for i in sorted(range(len(names)),key=lambda i:-abs(b[i][0]/max(.002,sb[i]))):
  if not full and abs(b[i][0])<1.5*sb[i]:continue
  print(names[i],*[round(x,4)for x in [a[i][0],se[i],b[i][0],sb[i],c[i][0],sc[i],*b[i][1:]]])
 return a,b,c
if __name__=='__main__':
 rows=take(sys.argv[1])
 a=[r for r in rows if '_N'in r[0]]
 t=[r for r in rows if '_N'not in r[0]]
 section(a,'modeled')
 if len(t)>80:section(t,'altered')
 for label,subset in [('short',[r for r in a if int(r[0].split('_N')[1])<400]),('large',[r for r in a if int(r[0].split('_N')[1])>=400])]:
  if len(subset)>120:section(subset,label,False)
