"""Predict contrasts on independently permuted designs. Never use judge labels."""
from orthogonal import *
from itertools import combinations
cross=list(combinations(range(16),2))
def factor_row(mask):
 signs=[2*(mask>>j&1)-1 for j in range(16)]
 return signs+[signs[i]*signs[j]for i,j in cross]
def features(row):
 n=row['n'];edges=row['arcs']/n
 return [max(-1.5,min(1.5,z))for z in [(n-350)/140,(min(5.,edges)-1.75)*.57,(row['mean_span']/n-.55)*3,(row['qsum']/n-36)*.047,(row['anchors']/row['budget']-.82)*4]]
def case_data(tag):
 data=raw(tag);group=json.load((g/tag/'info.json').open())['group']
 attrs={x['family']:features(x)for x in json.load((g/group/'manifest.json').open())['cases']}
 out={}
 for fam,row in data.items():
  mean=st.mean(y[0]for y in row.values())
  y=[v[0]-mean for v in row.values()];x=[factor_row(m)for m in row]
  d=[sum(v*t for v,t in zip(y,col))/16 for col in zip(*x)]
  assert len(d)==136 and abs(sum(y))<1e-7
  out[fam]=(x,y,d,attrs[fam])
 return out
def learn(data,clip=1.0):
 # Centered marginal correlations with shrinkage toward no interaction.
 w=tuple(data.values())
 d=[r[2]for r in w];feats=[r[3]for r in w]
 inputs=list(zip(*feats))
 def shrink(row,k):
  mu=st.mean(row);se=st.stdev(row)/len(row)**.5
  return math.copysign(max(abs(mu)-k*se,0),mu)
 b=[shrink(row,clip if i<16 else 2.15)for i,row in enumerate(zip(*d))]
 co=[]
 for attr in inputs:
  mu=st.mean(attr)
  co.append((mu,[shrink([x*(a-mu)for x,a in zip(row,attr)],1.7)for row in list(zip(*d))[:16]]))
 def predict(case,interact=False,cond=False):
  x,y,d,attr=case
  v=b.copy()
  if not interact:v=v[:16]
  if cond:
   for (m,a),f0 in zip(co,attr):
    for i,val in enumerate(a):v[i]+=(f0-m)*val*.6
  return [sum(a*u for a,u in zip(v,p))*.5 for p in x]
 return predict
def metrics(train,test):
 assert not set(train).intersection(test)
 for desc,parents,condensity in [('marginal',False,False),('marginal+features',False,True),('marginal+pairs',True,False),('all',True,True)]:
  model=learn(train)
  dif=[];corr=[];pred=[];error=[]
  for case in test.values():
   x,y,*_=case;z=model(case,parents,condensity)
   seq=sorted(zip(z,y),key=lambda p:-p[0])
   hi=[v for q,v in seq if q>=seq[7][0]]
   lo=[v for q,v in seq if q<=seq[-8][0]]
   dif.append(st.mean(hi)-st.mean(lo))
   pred.append(st.mean(q for q,v in seq[:8])-st.mean(q for q,v in seq[-8:]))
   corr.append(st.correlation(z,y)if min(z)<max(z)and min(y)<max(y)else 0)
   error.append(st.mean(v*v-(v-u)**2 for u,v in seq))
  print('%17s n %2d r %+.3f  delta %+.3f SE %.3f expected %+.3f positive %d MSEsaved %+.4f'%(desc,len(test),st.mean(corr),st.mean(dif),st.stdev(dif)/len(dif)**.5,st.mean(pred),sum(z>0 for z in dif),st.mean(error)))
def interactions(data):
 targets=list(zip(*(z[2]for z in data.values())))
 result=[]
 for i,(a,b)in enumerate(cross):
  vals=targets[16+i];mu=st.mean(vals);se=st.stdev(vals)/len(vals)**.5
  result.append([axes[a],axes[b],mu,se,mu/max(1.e-8,se)])
 return result
if __name__=='__main__':
 a,b=map(case_data,['lkortho_a','lkortho_b'])
 assert len(a)==25
 metrics(a,b)
 if len(b)==25:
  print('First group interaction screen, second group replication')
  trial=interactions(a);independent=interactions(b)
  with (k/'interaction_tests.csv').open('w')as dst:
   w=csv.writer(dst);w.writerow(['setting1','setting2','deltaA','seA','zA','deltaB','seB','zB'])
   top=sorted(zip(trial,independent),key=lambda ab:-abs(ab[0][-1]))
   for j,(x,y) in enumerate(top):
    w.writerow(x+y[2:])
    if j<8:print('%14s %14s %+.3f SE %.3f  %+.3f SE %.3f'%(*x[:4],*y[2:4]))
