"""Use a fitted arc preference to order candidates or to guide the walk.
All proposed moves are still evaluated with the original directed data."""
from cedar import *
def coefs(placeholder=False):
 if placeholder:return '{'+','.join('{.15}'for j in range(4))+'}'
 a={}
 for q in (d/'cedar.dat').read_text().splitlines():
  if q.startswith('fit '):
   _,name,t,*v=q.split()
   assert len(v)==24
   a[name,int(t)]=list(map(float,v))
 def make(k):
  return '{'+','.join('%.8g'%(.5*(x+y))for x,y in zip(a['study',k],a['reserve',k]))+'}'
 return '{'+','.join(make(j)for j in range(4))+'}'
def live(z,placeholder=False):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 decl='''static float belief[505][505];
static double cedarList,cedarIn,cedarCoal,cedarPrice,cedarCredit;
static int cedarMode;
static bool cedarOn;
'''
 sub('static void makeCandidates(){',decl+'static void makeCandidates(){')
 sub('return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];','''return weight[a][x]-alpha*bid[x]+cedarList*belief[a][x]>weight[a][y]-alpha*bid[y]+cedarList*belief[a][y];''')
 sub('  int k=count++;\n  while(k&&key[k-1]<value){','''  if(cedarOn)value+=cedarPrice*belief[u][v];
  int k=count++;
  while(k&&key[k-1]<value){''')
 sub('double x=weight[u][v]-alpha*res[u];int t=min(11,n);','''double x=weight[u][v]-alpha*res[u]+cedarIn*belief[u][v];int t=min(11,n);''')
 sub('  ev[i]+=conf*','  ev[i]+=cedarCoal*belief[a][b];\n  ev[i]+=conf*')
 sub('swap(weight[i][j],weight[j][i]);','swap(weight[i][j],weight[j][i]);swap(belief[i][j],belief[j][i]);')
 sub('float(strength*clamp(risk(u,v)-hurdle,0.,limit));','float(strength*(clamp(risk(u,v)-hurdle,0.,limit)+cedarCredit*belief[u][v]));')
 data=(d/'cedar.inc').read_text().replace('frac>=.248','frac>=((cedarMode&32768)?.171:(cedarMode&65536)?.324:.248)')+'''
 double spent=0,unit=0,total=0,frac=0;
 int arcs=0;
 void freeze(const State&s,double f,unsigned shortlist){
  double t=elapsed();
  if(mirrored)return;
  frozen=true;frac=f;
  const int mode=cedarMode;
  static constexpr double table[4][K]='''+coefs(placeholder)+''';
  auto w=table[mode&3];
  unit=.001+38*min(.01,s.invQG);
  double factor=(mode&4)?.38:(mode&8)?1.85:1.;
  if(mode&16)factor=-factor;
  if(mode&1048576)factor=0;
  cedarPrice=(mode&32)?0.:.84*factor;
  cedarIn=(mode&64)?0.:.155*factor*unit;
  cedarList=(mode&128)?.109*factor*unit:0;
  cedarCoal=(mode&256)?.17*factor*unit:0;
  cedarCredit=(mode&512)?.054*factor*unit:(mode&1024)?.021*factor*unit:0;
  cedarOn=true;
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   if(weight[u][v]<-1.e6||u==v)continue;
   auto r=features(s,u,v);
   double score=0;for(int j=0;j<K;j++)score+=w[j]*r.x[j];
   double prob=1./(1.+exp(-clamp(score,-30.,20.)));
   if(mode&2048)prob=r.x[13];
   if(mode&4096)prob=r.x[14];
   total+=prob;++arcs;
   double value=(mode&8192)?clamp(score,-9.,2.)*.53:(mode&16384)?4.*sqrt(prob):log1p(40*prob);
   if(mode&131072)value-=.55*r.x[10];
   if(mode&262144)value-=.42*r.x[11];
   if(mode&524288)value*=.5+.5*clamp(1.-r.x[13]*2.,0.,1.);
   if(!isfinite(value))abort();
   belief[u][v]=value;
  }
  if(mode&128)makeCandidates();
  for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}
  prepareIncoming();
  spent=elapsed()-t;
 }
 void show(long it,long ac){
  fprintf(stderr,"cedar %d %ld %ld %d %d %.5f %.6f %.6f\\n",cedarMode,it,ac,tick,arcs,total/N,frac,spent);
 }
} cedar;
'''
 sub('struct Filter{',data+'struct Filter{')
 sub(' const double curve=0.11,',' cedarMode=atoi(envs("MODE","0"));\n const double curve=0.11,')
 sub('   if(soft&&frac>=reflect','''   if(soft&&!cedar.frozen&&!(cedarMode&2097152)){
    cedar.see(s,frac,iters);
    if(cedar.ready(frac))cedar.freeze(s,frac,shortlist);
   }
   if(soft&&frac>=reflect''')
 sub('purse.reset();closeWindows();','cedar.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=live(loon(),'test'in sys.argv)
 if 'test' in sys.argv:print(len(z))
 else:(b/'cedar_live.cpp').write_text(z)
