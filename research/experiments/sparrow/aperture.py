"""Learn which joins of an active route will be shared by independently
optimized terminal solutions. Use generated inputs only. Probe and
production versions build identical features at the same search point."""
from workshop import *
variables=[
 'z','hist','z-dual','hist*hist','at0','at1','peak','past',
 'sat','p0','p1','charge','taxed','slack','both','common',
 'near','freq','wins','joint','behind','ahead','hist*weak','weak*weak'
]
stem=r'''
static double lensTime;
struct Aperture{
 static constexpr int K=24;
 struct Row{int u,v;float x[K];};
 double q,unit;
 void start(const State&s){
  q=.001*s.invQG;unit=1./(.001+38*min(.01,s.invQG));
 }
 double edge(int u,int v)const{
  return ((sr(u,v)&131071)*q-.002*rv(u,v))*unit;
 }
 Row features(const State&s,int i,int hits)const{
  int u=s.p[i],v=s.p[i+1];
  double z=edge(u,v),hist=hits/16.,dual=(res[u]+bid[v])*unit;
  double weak=clamp(z-dual,-2.,2.);
  double p0=res[u]*unit,p1=bid[v]*unit;
  int k=0;while(k<min(PREFN[u],8)&&(PREF[24*u+k]&65535)!=v)++k;
  double at0=k==0,at1=1./(1.+k);
  int current=0,old=0;
  for(int j=0;j<recent.count;j++)if(recent.next[u][j]==v){
   current+=j<6;old+=j>=12;
  }
  double peak=current/6.,past=old/4.,sat=hits==16;
  double charge=clamp((O[u]*PIN[v]-O[v]*PIN[u])*(INV_B*unit*N),-3.,3.);
  double taxed=clamp(tax[u][v]*unit,0.,4.);
  int a=max(lo[u],lo[v]-1),b=min(hi[u],hi[v]-1);
  double slack=min(1.,min(i-a,b-i)*.1);
  double both=double(b-a)/N,common=double(min(hi[u]-lo[u],hi[v]-lo[v]))/N;
  double near=pred[v].empty()+succ[u].empty(),freq=min(8.,double(pred[v].size()+succ[u].size()))/8.;
  double wins=0,joint=0;
  for(int j=0;j<min(5,PREFN[u]);j++){
   int t=PREF[u*24+j]&65535;
   if(t==v)continue;
   double gain=edge(u,t)-z+(bid[v]-bid[t])*unit;
   wins=max(wins,clamp(.85+gain,0.,1.5));
   joint=max(joint,clamp(.65+gain-.8*abs(s.pos[t]-i)/N,0.,1.5));
  }
  auto rating=[&](int a,int b){return clamp(edge(a,b)-(res[a]+bid[b])*unit,-2.,2.);};
  double behind=i?rating(s.p[i-1],u):0.,ahead=i+2<N?rating(v,s.p[i+2]):0.;
  Row r;r.u=mirrored?v:u;r.v=mirrored?u:v;
  ASSIGN
  return r;
 }
 RECORD
} aperture;
'''
def instrument():
 z=dunlin()
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 body=r'''
 double next=.066;
 void sample(const State&s){
  if(lensTime<next)return;
  next+=.08;
  FILE*f=fopen(getenv("AP_OUTPUT"),"ab");if(!f)abort();
  start(s);
  int n=N-1;fwrite(&n,4,1,f);fwrite(&lensTime,8,1,f);
  for(int i=0;i<n;i++){
   Row r=features(s,i,trust[s.p[i]]);
   for(float x:r.x)if(!isfinite(x))abort();
   fwrite(&r,sizeof(r),1,f);
  }
  fclose(f);
 }
'''
 assign='\n  '.join(f'r.x[{i}]={v};'for i,v in enumerate(variables))
 sub('static void updateCoalitions(',stem.replace('ASSIGN',assign).replace('RECORD',body)+'static void updateCoalitions(')
 sub(' na=0;trust[s.p.back()]',' aperture.sample(s);\n na=0;trust[s.p.back()]')
 sub('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;lensTime=frac;')
 return z
if __name__=='__main__':
 assert len(variables)==24
 save('aperture',safe(instrument()))
