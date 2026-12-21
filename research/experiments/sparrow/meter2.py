"""Within-trajectory speed comparison for Codeforces Custom Invocation.
The timing driver samples a different randomized permutation of eight
implementations every 16,384 iterations. Each group includes the baseline.
Output is the mean capped log speedup in percent and its sample SEM."""
from falcon import *
from throughput import timed
from blink import blink
from light import ps,ast
def source():
 z=timed(blink(falcon()),'meter')
 a=z.index(' template<class Reject>bool run(int from,',z.index('bool packed('))
 e=z.index(' template<class Reject>bool normal(',a)
 z=z[:a]+''' template<class Reject>bool run(int i,int j,int shift,int&diff,Reject&reject)const{
  if(i>j)return true;
  if(fastwindow==8)return normal(i,j,shift,diff,reject);
  return packed(i,j,shift,diff,reject);
 }
'''+z[e:]
 z=z.replace('static void anneal(','''struct CycleMeter{
 RNG alt{2026121409};
 int order[8]={8,0,1,2,4,5,6,7},t=8,n=0;
 double spent[9]={},sum[9]={},sq[9]={};
 chrono::steady_clock::time_point start;
 void step(long it){
  auto now=chrono::steady_clock::now();
  if(it)spent[fastwindow]=max(1.,double(chrono::duration_cast<chrono::nanoseconds>(now-start).count()));
  if(t==8){
   if(it){
    ++n;
    for(int i:order){
     double z=clamp(100*log(spent[8]/spent[i]),-29.,29.);
     sum[i]+=z;sq[i]+=z*z;
    }
   }
   for(int i=7;i>0;i--)swap(order[i],order[alt.range(i+1)]);
   t=0;
  }
  fastwindow=order[t++];
  start=chrono::steady_clock::now();
 }
 void show(long it){
  printf("n%d i%ld ",n,it);
  for(int i=0;i<8;i++)if(i!=3){
   double a=sum[i]/n,b=sqrt(max(0.,sq[i]/n-a*a)/(n-1));
   printf("%d %.2f %.2f ",i,a,b);
  }
 }
}cycleMeter;
static void anneal(''')
 z=z.replace(' fastwindow=atoi(envs("MODE","0"));','')
 z=z.replace('   tick=1+timeoutR+int(iters>>10);','   tick=1+timeoutR+int(iters>>10);if(!(iters&2047))cycleMeter.step(iters);')
 z=z.replace('purse.reset();closeWindows();','cycleMeter.show(iters);purse.reset();closeWindows();')
 z=z.replace('   anneal(cur,rng,TL*cutoff,.7);','   chronicle.active=mobility>.26*N*N&&M<2*N;anneal(cur,rng,TL*cutoff,.7);')
 z=z.replace('int M=modeCF==2?4*N:modeCF?N:0;', 'int M=modeCF==2?4*N:modeCF==3?N/5:modeCF==4?0:modeCF?N:0;')
 z=z.replace('int z=1+sim.range(modeCF==2?93:270);','int z=modeCF>=3?360:1+sim.range(modeCF==2?93:270);')
 z=z[:z.index('   printf("T %.4f')]+'''   printf("pts %.6f ok %d\\n",100*exp(BEST_F)/U,int(validOrder(BEST.p)&&fullCost(BEST.p)<=B));
   return 0;
}
'''
 for k in ('cycleMeter.step','cycleMeter.show','chronicle.active=mobility','"meter p%'):assert k in z,k
 return z
def publish(name,z):
 squeeze(name,z,540,66300)
 file=b/(name+'_min.cpp');mp=file.with_suffix('.map')
 names=ast.literal_eval(mp.read_text())
 restore={names.pop(x):x for x in ('vector_size','memcmp','pow','sqrt','time_point','duration_cast','nanoseconds','count') if x in names}
 file.write_text(ps.lex.sub(lambda m:restore.get(m[0],m[0]),file.read_text()))
 mp.write_text(repr(names))
 t=file.read_text();assert ps.cr(t)<=65536
 v=0
 for u in ''.join(t.split()):v=(31*v+ord(u))&0xffffffff
 print(name,len(t),v,ps.cr(t))
if __name__=='__main__':publish('meter2',source())
