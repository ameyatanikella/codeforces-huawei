"""Estimate whether shifting the distribution of local validation
inputs toward broad reference behavior improves version rankings.
Use only historical control summaries for adjusting weights."""
from predict import *
def features(a,b,c):
 x=st.mean(a);y=st.mean(b);z=st.mean(c)
 v=(x-35)/10
 w=st.mean(math.log1p(100*abs(i-j))for i,j in combinations(a,2))
 return [v,v*v,w,math.asinh(100*(x-.5*(y+z)))]
def means(mat):
 return [st.mean(v)for v in zip(*mat)]
def targets():
 history=list(csv.DictReader((d/'history.csv').open()))
 used=['spinnaker_g23','v38_original_g23','v38_original_g23_r2','v38_original_g23_r3','v36d_g23']
 pay=defaultdict(list)
 for r in csv.DictReader(open('research/results/official_results.csv')):
  if r['version'] in used:
   q=pay[r['version']];assert int(r['test'])==len(q)+1
   q.append(float(r['points']))
 assert all(len(pay[k])==25 for k in used)
 v=[]
 for i,row in enumerate(history):
  assert int(row['test'])==i+1
  a=[pay[used[0]][i],float(row['aggressive_402866368']),float(row['aggressive_402875153'])]
  b=[pay[t][i]for t in used[1:4]]
  v.append(features(a,b,[pay[used[4]][i]]))
 assert len(v)==25
 return means(v)
def solve(g,m):
 a=[r[:]+[t]for r,t in zip(g,m)]
 for i in range(len(a)):
  v=a[i][i];assert v>0
  a[i]=[b/v for b in a[i]]
  for j in range(len(a)):
   if i!=j:a[j]=[x-a[j][i]*y for x,y in zip(a[j],a[i])]
 return [h[-1]for h in a]
def weights(m):
 mu=means(m);ratio=[max(1.e-6,st.pstdev(r))for r in zip(*m)]
 g=lambda r:[(x-z)/s for x,z,s in zip(r,mu,ratio)]
 norm=list(map(g,m))
 v=targets();gap=g(v);n=len(m)
 cols=list(zip(*norm));a=[[cross(q,p)/n+.25*(i==j) for i,q in enumerate(cols)]for j,p in enumerate(cols)]
 beta=solve(a,gap)
 assert max(abs(cross(q,beta)-t)for q,t in zip(a,gap))<1.e-8
 w=[max(.4,min(2.5,1+cross(r,beta)))for r in norm]
 adj=[cross(p,w)/sum(w)for p in zip(*m)]
 print('cases',n,'effective %.1f'%(sum(w)**2/cross(w,w)),'CF target, original, shifted',*['['+' '.join('%.3f'%t for t in r)+']'for r in [v,mu,adj]])
 return w
def data(tags,keys):
 out=[]
 for t in tags:
  ctrl=defaultdict(lambda:defaultdict(list));z=defaultdict(lambda:defaultdict(list))
  for r in csv.DictReader((d/(t+'.csv')).open()):
   c=r['case'];k=r['name'].removesuffix(':r').removesuffix('_min')
   if k in ['spinnaker','v38_original','v36d']:ctrl[c][k].append(float(r['points']))
   if t.startswith('observe'):
    if not k.startswith('observe_'):continue
    k=k[8:]
   if k in keys:
    assert 1.4<float(r['time'])<2.3 and float(r['points'])>0
    z[c][k].append(float(r['points']))
  assert set(ctrl)==set(z) and len(z)==25,(t,len(z))
  for c,q in z.items():
   assert set(q)==set(keys),(t,c,set(keys)-set(q))
   b=ctrl[c];assert len(b['spinnaker'])==len(b['v38_original'])==2 and len(b['v36d'])==1
   a=[st.mean(q[k])for k in keys];avg=st.mean(a)
   out.append((features(b['spinnaker'],b['v38_original'],b['v36d']),[x-avg for x in a],ranks(a)))
 return out
def examine(tags,ranges):
 o=order0();k=list(o)
 assert len(k)>=max(hi for _,hi in ranges)
 print(' '.join(tags))
 for x0,x1 in ranges:
  names=k[x0:x1];y=[o[t]for t in names]
  m,u,v=zip(*data(tags,names))
  w=weights(m)
  print(names[0],names[-1],len(names),'metric / corr / rank / pairs / pct')
  for label,r in [('score',u),('rank',v)]:
   for kind,h in [('uniform',[1]*len(w)),('adjusted',w)]:
    x=[cross(a,h)/sum(h)for a in zip(*r)]
    n,s=concord(x,y)
    print('%-8s %-9s %+.3f %+.3f %4d/%4d %.1f'%(label,kind,corr(x,y),corr(ranks(x),ranks(y)),n,s,100*n/s))
if __name__=='__main__':
 if len(sys.argv)>1:
  n=int(sys.argv[1]);examine(sys.argv[2:],[(n-24,n-12),(n-12,n),(n-24,n)])
 else:
  examine('rowanP rowanT juniperV juniperM wakeF wakeD bondC bondL observeL observeM'.split(),[(22,50)])
  examine('bondC bondL resinA resinH quarryW quarryA'.split(),[(22,51),(51,63),(22,63)])
