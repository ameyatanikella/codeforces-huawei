from build import *
import random,subprocess,os
def emit():
 extra=r'''
  vector<int> trial(N);double check=-1e20;
  auto sum=[&](const vector<int>&v){
   if(!validOrder(v))return -1e30;
   double z=-fullCost(v)*scale;for(int i=1;i<N;i++)z+=e(v[i-1],v[i]);return z;
  };
  auto walk=[&](auto&&self,int i,int j,int used)->void{
   if(i==N){check=max(check,sum(trial));return;}
   if(j<n){trial[i]=anchor[j];self(self,i+1,j+1,used);}
   for(int t=0;t<k;t++)if(!(used>>t&1)){
    copy_n(s.p.data()+a[t].i,a[t].n,trial.data()+i);
    self(self,i+a[t].n,j,used|(1<<t));
   }
  };
  walk(walk,0,0,0);
  double val=sum(vector<int>(order,order+N));
  if(abs(val-check)>1.e-7){fprintf(stderr,"FAIL N=%d k=%d selected %.11lf optimal %.11lf\n",N,k,val,check);exit(2);}
  verified++;
 '''
 code=(d/'float.inc').read_text().replace('  if(p||m)abort();','  if(p||m)abort();\n'+extra).replace('int attempts=0','int verified=0,attempts=0')
 hook='''static Floats z;z.prepare(cur);
 for(int z0=0;z0<36;z0++){z.mode=rng.range(256);z.limit=2+rng.range(min(N-2,5));z.solve(cur,rng,0.);}
 fprintf(stderr,"%d",z.verified);'''
 (b/'floatcheck.cpp').write_text(probe(s,code,hook))
def check():
 r=random.Random(791374)
 root=b/'unit';root.mkdir(exist_ok=True)
 total=0
 for z in range(160):
  n=5+z%5;v=list(range(n));r.shuffle(v)
  def agent():return (r.randint(1,100),r.randint(1,1000),r.randint(1,500),r.randint(1,400))
  def grid():return [' '.join(str(r.randint(0,p)/1000) for j in range(n))for p in (100000,1000)for i in range(n)]
  t=root/(str(z)+'.in');o=t.with_suffix('.out');density=[0,.08,.23,.35][z%4];f=list(range(n))
  pred=[(a+1,c+1)for i,a in enumerate(v)for c in v[i+1:]if r.random()<density]
  with t.open('w')as w:
   print(n,290,25000000,file=w)
   for _ in range(n):print(*agent(),file=w)
   for row in grid():print(row,file=w)
   print(len(pred),file=w)
   for row in pred:print(*row,file=w)
   for j in range(n):
    p=v.index(j);print(*( (r.randint(1,p+1),r.randint(p+1,n)) if z%3 else (1,n)),file=w)
  o.write_text(' '.join(str(x+1)for x in v)+'\n')
  proc=subprocess.run([b/'floatcheck'],stdin=t.open(),capture_output=True,env=dict(os.environ,START=str(o)))
  assert not proc.returncode,(z,proc.stderr)
  total+=int(proc.stderr)
 print('exact DP checks:',total,flush=True)
if __name__=='__main__':emit() if sys.argv[1]=='emit' else check()
