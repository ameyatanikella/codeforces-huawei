"""Frozen prediction from first-generation changes to later-generation
totals. Coefficients are diagnostics about local metrics, used outside
the solvers only. See prediction_plan.txt for the specified penalty."""
from predict import *
from lat_effect import inverse
from release_pairs import compare_pair
def derive(keys,groups):
 mat=[[]for _ in keys]
 for tag in groups:
  m=panel(tag,keys)
  assert len(m)==25 and all(len(x)==len(keys)for x in m.values())
  for case in m.values():
   # Use the centroid over training versions as a common reference.
   # Its score and the average logarithm differ by a Jensen gap. Assign
   # that gap to the quality intercept so the contributions add exactly.
   p,c,r,q,t=map(st.mean,zip(*(case[n]for n in keys[:22])))
   b=(p,c,r,math.log(p)-c-r)
   for j,n in enumerate(keys):
    u=case[n]
    # If this version has repeated runs, decompose each run using the
    # same pooled log-quality intercept convention.
    m0=(u[0],u[1],u[2],math.log(u[0])-u[1]-u[2])
    mat[j].append(compare_pair([m0],[b]))
 return [list(map(st.mean,zip(*v)))for v in mat]
def fit1(X,y):
 n=len(y)
 c=[st.mean(q) for q in zip(*X)]
 cols=[[r[i]-t for r in X] for i,t in enumerate(c)]
 penalty=sum(cross(x,x)for x in cols)/12
 A=inverse(cols,penalty/n)
 residual=[v-sum(x)for v,x in zip(y,X)]
 g=[cross(q,residual)for q in cols]
 w=[1+cross(row,g)for row in A]
 return w,st.mean(y)-cross(c,w)
def forecast(tags):
 o=order0();keys=list(o)[:51];y=[o[k]for k in keys]
 rows=derive(keys,tags)
 z=[q[1:]for q in rows]
 assert all(abs(sum(q[1:])-q[0])<1.e-6 for q in rows)
 w,b=fit1(z[:22],y[:22])
 print('matched panels',*tags)
 print('coefficients cost risk quality',*['%.4f'%t for t in w])
 yh=[cross(r,w)+b for r in z]
 for tag,m,n in [('before Falcon',0,22),('forecast',22,51)]:
  print(tag)
  for label,var in [('model',yh),('plain',[r[0]for r in rows]),('bill',[r[0]for r in z])]:
   x=var[m:n];t=y[m:n];ww,h=concord(x,t)
   print('%8s r %+.3f rho %+.3f  %d/%d'%(label,corr(x,t),corr(ranks(x),ranks(t)),ww,h))
 with (d/'projection51.csv').open('w')as f:
  r=csv.writer(f);r.writerow(['version','sample','actual','prediction','score','cost','risk','quality'])
  for j,k in enumerate(keys):r.writerow([k,'fit'if j<22 else'eval',y[j],yh[j],*rows[j]])
if __name__=='__main__':forecast(sys.argv[1:]or['wakeF','wakeD'])
