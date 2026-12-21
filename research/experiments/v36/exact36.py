"""End-to-end scoring reference. Only uses the parsed output order of each solver."""
import csv,itertools,math,random,subprocess,sys,os,hashlib
from pathlib import Path
from decimal import Decimal
D=Path(os.environ['D'])
label,*arms=sys.argv[1:]
folder=D/label;folder.mkdir(exist_ok=True)
R=random.Random(36801755)
passed=feasible=raw=0
def scorer(src,out,expected=None):
 r=subprocess.run([D/'score',src,out],text=True,capture_output=True,timeout=5)
 fields=dict(s.split(': ',1)for s in r.stdout.splitlines())
 if expected:
  assert fields['valid']=='no' and expected in fields['reason'] and r.returncode==1 and float(fields['points'])==0,(src,out,r.stdout)
 else:assert fields['valid']=='yes' and not r.returncode,(src,out,r.stdout)
 return fields
def case(n,j,results):
 global passed,feasible,raw
 def decimal(t):return ('%d.%03d'%(t//1000,t%1000)).rstrip('0').rstrip('.')
 def seq(a):return [x for row in a for x in row]
 def rnd(mx):return R.choice([0,1,mx,R.randrange(1,mx+1)])
 agents=list(range(n));R.shuffle(agents)
 l0=R.choice([1,200000,16977])
 q=[0 if j%5==0 else rnd(100000) for a in agents]
 o=[rnd(50000) for a in agents];pi=[max(1,rnd(10000))for a in agents];po=[max(1,rnd(10000)) for a in agents]
 g=[[0 if i==k or j%7==0 else 33333 if j%7==1 else rnd(100000)for k in range(n)]for i in range(n)]
 e=[[0 if i==k or j%9==1 else rnd(1000)for k in range(n)]for i in range(n)]
 edges=[(u,v)for u,v in itertools.combinations(agents,2)if R.random()<(0 if j%3==1 else .27)]
 windows=[(0,n-1) if j%3==1 else (R.randint(0,agents.index(i)),R.randint(agents.index(i),n-1)) for i in range(n)]
 if j==1:edges=[];q=[0,0];o=[0,50000];pi=[10000,1];po=[1,1];agents=[0,1];windows=[(0,1)]*2
 if j==9:edges=[(0,1)];agents=[0,1];windows=[(0,1)]*2
 if j==17:edges=[];agents=[0,1];windows=[(0,0),(1,1)]
 fixed=l0*sum(pi)+sum(x*y for x,y in zip(o,po))
 def bill(p):return fixed+sum(o[a]*pi[b]for a,b in itertools.combinations(p,2))
 B=bill(agents)+(0 if j%2 or n>=9 else R.randrange(1,300000000))
 def score(p):
  G=sum(g[u][v] for u,v in zip(p,p[1:]));E=sum(e[u][v] for u,v in zip(p,p[1:]));C=bill(p)
  base=sum(q)+100000*(n-1)
  return 100*((sum(q)+G)/base if base else 1)*math.exp(-C/B-.000002*E),C,G,E
 def ok(p):return all(windows[a][0]<=i<=windows[a][1]for i,a in enumerate(p))and all(p.index(u)<p.index(v)for u,v in edges)
 # Enumerate exactly, skipping prefixes with an illegal placement or a missing prerequisite.
 best=-1.;perms=0
 def search(p,left):
  nonlocal best,perms
  if not left:
   perms+=1
   v,c,_,_=score(p)
   if c<=B:best=max(best,v)
   return
  k=len(p)
  for v in sorted(left):
   if not windows[v][0]<=k<=windows[v][1] or any(y==v and x in left for x,y in edges):continue
   search(p+(v,),left-{v})
 search((),set(agents));feasible+=perms;raw+=math.factorial(n);assert best>=0
 toks=[n,l0,B]+seq(zip(map(decimal,q),o,pi,po))+list(map(decimal,seq(g)))+list(map(decimal,seq(e)))+[len(edges)]+[a+1 for a in seq(edges)+seq(windows)]
 data=''.join(R.choice([' ','\t','\v',' \n','\r\n','\f','\t '])+str(v) for v in toks)
 src=folder/(str(j)+'.in');src.write_bytes(data.encode())
 results0=[]
 for arm in arms:
  r=subprocess.run([D/arm],input=data.encode(),timeout=7,capture_output=True,check=True)
  out=folder/(str(j)+'_'+arm+'.out');out.write_bytes(r.stdout);assert not r.stderr,(j,arm,r.stderr)
  fields=scorer(src,out);p=tuple(int(a)-1 for a in r.stdout.split())
  assert sorted(p)==list(range(n)) and ok(p)
  v,c,G,E=score(p)
  assert c<=B and fields['cost']==f'{c} / {B}'
  assert Decimal(fields['gain'])*1000==G and Decimal(fields['risk'])*1000==E
  assert abs(v-float(fields['points']))<6.e-10 and abs(best-v)<1.e-9,(j,arm,best,v,fields)
  results.writerow([j,n,arm,perms,format(best,'.12f'),fields['points'],c,G,E,hashlib.sha256(r.stdout).hexdigest()])
  results0.append(r.stdout);passed+=1
 if len(arms)>=2 and 'readable' in arms and 'v36' in arms:
  assert results0[arms.index('readable')]==results0[arms.index('v36')]
 for txt,why in ([(b'1 1','duplicate'),(b'1 2 2','extra'),(b'2 1','budget'),(b'0 2','outside'),(b'1','not enough'),(b'1 2x','decimal')] if j==1 else [(b'2 1','precedence')]if j==9 else [(b'2 1','position')]if j==17 else []):
  out=folder/(str(j)+'_'+why.replace(' ','_')+'.out');out.write_bytes(txt);scorer(src,out,why)
with open(label+'.csv','w')as f:
 w=csv.writer(f);w.writerow('test n arm permutations optimum points cost gain_milli risk_milli sha256'.split())
 for j in range(112):case(1+j%8,j,w)
 for j in range(112,120):case(9+j%2,j,w)
print(passed,'small output orders matched the independently enumerated optimum on 120 inputs.',feasible,'topological window-feasible permutations out of',raw,'orders.')
print('Invalid controls for duplicates, trailing tokens, over-budget, out-of-range, missing, malformed, backwards and outside-window outputs all rejected.')
