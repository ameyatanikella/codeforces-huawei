"""Sample coherent intervals using resource and window losses and the most recent joins."""
from common import *
import difflib
sys.path.insert(1,str(d.parent/'v46'))
from batch import batch
def plan(s):
 s=sub(s,'static void updateCoalitions(const State&s,RNG&rng){',r'''struct Parts48{
 // A block has only one displacement. Estimate the cost of giving up
 // independent shifts within the same neighborhood.
 double rate=atof(envs("LOSS48",".48")),heat=atof(envs("RANDOM48",".115")),join=atof(envs("JOIN48",".11")),win=atof(envs("BOUND48",".06"));
 int width=atoi(envs("LEN48","10"));
 double dp[506];
 int cut[506];
 void solve(const State&s,const double*ev,double threshold,RNG&rng){
  double scale=.001+40*s.invQG;
  dp[0]=0;
  for(int i=0;i<N;i++){
   int x=s.p[i];
   int a=max(0,i-width),b=min(N,i+width+1);
   double drift=((s.PO[b]-s.PO[a])*PIN[x]-(s.PP[b]-s.PP[a])*O[x])*(double(width)*INV_B/(b-a));
   int left=min(width,max(0,i-lo[x])),right=min(width,max(0,hi[x]-i));
   for(int y:pred[x])left=min(left,i-s.pos[y]-1);
   for(int y:succ[x])right=min(right,s.pos[y]-i-1);
   force[i]=clamp(drift/scale,-2.,2.);
   slack[i]=left+right;
   noise[i]=heat*(rng.range(65536)*(.00006103515625)-2.);
  }
  for(int i=0;i<N;i++){
   double cost=0,sum=0,absSum=0,best=-1e20;
   int l=width,r=width,free=0;
   for(int j=i;j>=max(0,i-15);j--){
    if(j<i)cost+=(ev[j]-threshold)/scale+join;
    int x=s.p[j];
    l=min(l,max(0,j-lo[x]));
    r=min(r,max(0,hi[x]-j));
    sum+=force[j];absSum+=abs(force[j]);free+=slack[j];
    double loss=.5*(absSum-abs(sum));
    double spread=double(max(0,free-(l+r)*(i-j+1)))/width;
    double z=dp[j]+cost-rate*loss-win*spread+noise[j];
    if(z>best)best=z,cut[i+1]=j;
   }
   dp[i+1]=best;
  }
  for(int i=N;i>0;){
   int j=cut[i];
   for(int k=j;k<i;k++)coalFwd[s.p[k]]=i-k,coalBwd[s.p[k]]=k-j+1;
   i=j;
  }
 }
 double force[505],noise[505];
 int slack[505];
} parts48;
static void updateCoalitions(const State&s,RNG&rng){''')
 i=s.index(' int start=0;',s.index('static void updateCoalitions('))
 j=s.index('\n}\nstatic int BADA',i)
 return s[:i]+' parts48.solve(s,ev,thr,rng);'+s[j:]
def freeze(name,rate='.48',heat='.115',join='.11',win='.06',width='10'):
 s=plan(batch(base()))
 i=s.index(' double rate=atof(envs("LOSS48"')
 j=s.index(' double dp[506];',i)
 s=s[:i]+f' static constexpr double rate={rate},heat={heat},join={join},win={win};\n static constexpr int width={width};\n'+s[j:]
 s=s.replace('Routing v38.','Routing v48.')
 (d/(name+'.diff')).write_text(''.join(difflib.unified_diff(base().splitlines(True),s.splitlines(True),fromfile='solver_v38_original.cpp',tofile='solver_v48.cpp')))
 release(name,s,extra='Parts48 parts48 noise absSum force slack lanes zeros'.split())
 write(name+'_stats',counts(s))
if __name__=='__main__':
 if len(sys.argv)==1:
  write('counter',counts(base()))
  write('study',counts(plan(batch(base()))))
 else:freeze(*sys.argv[1:])
