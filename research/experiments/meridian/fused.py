from build import *
def hot(z,both=False,scalar=3):
 start=z.index('static bool chainStep(')
 end=z.index('// Track connections that persist',start)
 original=z[start:end]
 core=original
 z=replace(z,'static uint32_t junction[505][505];', '''static uint32_t junction[505][505];
struct Charge{uint32_t ge;float back;};
static Charge combined[505][505];''')
 z=replace(z,'  for(int v=0;v<N;++v)junction[u][v]=', '  for(int v=0;v<N;++v)combined[u][v].ge=junction[u][v]=')
 z=replace(z,'   rebate[u][v]=float(strength*clamp(', '   combined[u][v].back=rebate[u][v]=float(strength*clamp(')
 core=replace(core,'  int a0=s.p[g-1],b0=s.p[g];uint32_t old=junction[a0][b0];', '  Charge removed=combined[u][v];')
 core=section(core,'   int xi=i==g?', '   ll po=s.PO[i]', '''   int xi=s.p[i-1],yi=i<N?s.p[i]:N,xj=j?s.p[j-1]:N,yj=s.p[j];
   Charge one=combined[xi][yj],other=i==g?combined[xj][yj]:combined[xi][yi];
   uint32_t two=removed.ge+other.ge;
   float d0=i==g?removed.back:other.back,d1=i==g?other.back:removed.back;
''')
 core=replace(core,'    uint32_t A=one+junction[xj][yk]+junction[xk][yi],Z=two+junction[xk][yk];','''    Charge a1=combined[xj][yk],a2=combined[xk][yi],last=combined[xk][yk];
    uint32_t A=one.ge+a1.ge+a2.ge,Z=two+last.ge;''')
 core=replace(core,'    rem+=bonus=relief.local(xi,xj,xk,yi,yj,yk);','    rem+=bonus=one.back+a1.back+a2.back-d0-d1-last.back;')
 core=replace(core,'    auto weak=[&](int x,int y){','    auto weak=[&](int x,int y,unsigned e){')
 core=replace(core,'     uint32_t e=junction[x][y];','')
 core=replace(core,'weak(xi,yj),weak(xj,yk),weak(xk,yi)','weak(xi,yj,one.ge),weak(xj,yk,a1.ge),weak(xk,yi,a2.ge)')
 if scalar:
  # Equivalent tests for the tiny side of a cut. Compare rejection after each side.
  scalarcase='''  if(to-from<LENGTH){
   int p=0;
   for(int k=from;k<=to;k++){
    int d=max(0,max(LOK[k]-sh,HIK[k]+sh));
    if(d>8)return false;
    p+=d*weight[k];
   }
   diff+=p;return !reject(diff);
  }
'''.replace('LENGTH',str(scalar))
  if both:
   code=z[z.index(' template<class Reject>bool run('):z.index(' void update(const State&s,const Move&m,int diff)')]
   more=replace(code,'  if(from>to)return true;', '  if(from>to)return true;\n'+scalarcase).replace('run(','simple(').replace('delta(','compactDelta(')
   z=replace(z,code,code+more)
   core=core.replace('w.delta(','w.compactDelta(')
  else:z=replace(z,'  if(from>to)return true;', '  if(from>to)return true;\n'+scalarcase)
 if both:
  core=original+core.replace('chainStep(', 'groupStep(')
 return replace(z,original,core)
def compare(z,scalar=3):
 z=hot(z,True,scalar)
 z=replace(z,'static bool retried;', '''struct SampleStats{
 uint64_t duration[2]={},calls[2]={},wins[2]={},levels[2]={};
 int group=0,control=0;
 RNG coin{4347665};
 static uint64_t ns(){return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count();}
 bool tryOne(State&,WindowPenalty&,const Move&,double,double,double,int);
} compare;
static bool retried;''')
 z=replace(z,' if(depth==prevDepth)retried=false;', ' ++compare.levels[compare.group];if(depth==prevDepth)retried=false;',2)
 z=replace(z,'// Track connections that persist', '''bool SampleStats::tryOne(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){
  group=control<2?control:coin.range(2);
  auto st=ns();
  bool win=group?groupStep(s,w,m,room,price,pressure,depth):chainStep(s,w,m,room,price,pressure,depth);
  duration[group]+=ns()-st;calls[group]++;wins[group]+=win;
  return win;
}
// Track connections that persist''')
 z=replace(z,'if(chainStep(s,win,m,d+coin,price,pressure,prevDepth))','if(compare.tryOne(s,win,m,d+coin,price,pressure,prevDepth))')
 return z
def clockrun(z,control=None):
 z=compare(z)
 z=replace(z,'static void anneal(State&s,', '''static unsigned long workAt;static unsigned routeStamp;
static void anneal(State&s,''')
 key='   double t=elapsed();\n   tick='
 z=replace(z,key,'''   double t=elapsed();
   if(workAt){
    t=start+double(iters)*(deadline-start)/workAt;
    routeStamp=routeStamp*2654435761U+(unsigned(s.cost)^unsigned(s.Gi)^unsigned(s.Ei));
   }
   tick=''')
 z=replace(z,'   double frac=(t-start)*invDur;fraction=frac;', '   double frac=workAt?double(iters)/workAt:(t-start)*invDur;fraction=frac;')
 z=replace(z,'purse.reset();closeWindows();',r''' fprintf(stderr,"%d %lu %u %ld %ld %llu %llu %llu %llu %llu %llu %llu %llu %.6f\n",compare.control,workAt,routeStamp,iters,accepted,
  (unsigned long long)compare.calls[0],(unsigned long long)compare.levels[0],(unsigned long long)compare.wins[0],(unsigned long long)compare.duration[0],
  (unsigned long long)compare.calls[1],(unsigned long long)compare.levels[1],(unsigned long long)compare.wins[1],(unsigned long long)compare.duration[1],double(clock()-CPU_START)/CLOCKS_PER_SEC);
purse.reset();closeWindows();''')
 z=replace(z,' readAll();',' workAt=atoi(envs("WORK","0"));compare.control=atoi(envs("TRIAL","2"));\n readAll();')
 z=replace(z,'   if(N>=50&&!BEST.p.empty()){','   if(!workAt&&N>=50&&!BEST.p.empty()){')
 z=replace(z,'  polish(s,TL*0.994);','  if(!workAt)polish(s,TL*0.994);')
 z=replace(z,'  if(!BEST.p.empty()&&elapsed()<TL){','  if(!workAt&&!BEST.p.empty()&&elapsed()<TL){')
 return z
if __name__=='__main__':
 z=clockrun(kagu())
 if len(sys.argv)>1:compile_one('clockrun',z)
 else:print(len(z))
