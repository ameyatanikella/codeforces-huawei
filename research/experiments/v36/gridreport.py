from surface import *
def median(v):return st.median(v)
def symfit(X,y,weights,alpha):
 # ridge by weighted Gram matrix using Cholesky
 n,p=len(X),len(X[0])
 gram=[[0.]*p for _ in range(p)];b=[0.]*p
 for x,z,wt in zip(X,y,weights):
  nz=[(i,u)for i,u in enumerate(x)if u]
  for i,u in nz:
   v=u*wt;b[i]+=v*z;r=gram[i]
   for j,s in nz:
    if j>i:break
    r[j]+=v*s
 for i,w in enumerate(gram):
  w[i]+=alpha
  for j in range(i):
   h=gram[j]
   w[j]=(w[j]-sum(w[k]*h[k]for k in range(j)))/h[j]
   b[i]-=w[j]*b[j]
  w[i]=sqrt(max(1.e-10,w[i]-sum(f*f for f in w[:i])))
  b[i]/=w[i]
 for i in range(p-1,-1,-1):
  b[i]=(b[i]-sum(gram[j][i]*b[j] for j in range(i+1,p)))/gram[i][i]
 return b
def dot(x,b):return sum(a*c for a,c in zip(x,b))
def fit(rows,cv=0):
 X=[];Y=[];Z=[];D=[];parent=[];sets=[]
 for r in rows:
  k,f,features,pts,control=r
  avg=[st.mean(c*c for c in t)for t in zip(*(d[0]for d in pts))]
  yn=st.mean(d[-1][0]for d in pts)
  for d,o,t in pts:
   X.append(d);Y.append(o[0]*25);Z.append([x*x-a for x,a in zip(d,avg)]);D.append((t[0]-yn)*25)
   parent.append(int(k.split('_')[1])if f=='model'else int(k.split('_')[1])+26)
   sets.append(f)
 def estimate(x,y,rel,k0=-1):
  def ok(i):return k0<0 or parent[i]%6!=k0
  w=[min(1,1.35/max(1.e-7,abs(v)))if ok(i)else 0 for i,v in enumerate(y)]
  b=symfit(x,y,w,rel*len(y))
  w=[min(1,1.25/max(1.e-7,abs(v-dot(u,b))))if ok(i)else 0 for i,(u,v)in enumerate(zip(x,y))]
  return symfit(x,y,w,rel*len(y))
 odd=estimate(X,Y,.11);even=estimate(Z,D,.1)
 if cv:
  for x,y,rel in [(X,Y,.11),(Z,D,.1)]:
   vals=[];pred=[]
   for k in range(6):
    b=estimate(x,y,rel,k)
    for i,z in enumerate(y):
     if parent[i]%6!=k:continue
     vals.append(min(2,max(-2,z)));pred.append(dot(b,x[i]))
   win=sum(u*v>1.e-8 for u,v in zip(vals,pred));lost=sum(u*v<-1.e-8 for u,v in zip(vals,pred))
   corr=st.correlation(vals,pred)
   print('held by profile splits',win,lost,round(corr,4),'avg clipped vs random',round(st.mean(v*(1 if p>0 else -1)for v,p in zip(vals,pred)),4))
 return odd,even
if __name__=='__main__':
 rows=[t for g in sys.argv[1:]for t in data(g)];print('n',len(rows))
 subgroups=[[r for r in rows if r[1]==f]for f in ['model','shift','axes']]
 subgroups=[r for r in subgroups if len(r)>10]
 allr=fit(rows,1);subfits=[fit(sub) for sub in subgroups]
 print('parameter pooled robust slope, curvature then slope, curvature by family')
 for i,t in enumerate(names):
  print(f'{t:>11}',*['%+.3f'%h[i]for r in [allr]+subfits for h in r])
 for group in [rows]+subgroups:
  dat=list(zip(*(t[4]for t in group)))
  print(len(group),*[round(st.mean(v)*25,4)for v in dat])
  for it in range(2):
   print('vs v27b WLT',*[sum((u>0)-(u<0)==j for u in dat[it])for j in [1,-1,0]])
