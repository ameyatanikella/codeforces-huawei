// Short tenure guided local search. Keep the penalties separate from
// the route score. Repeated penalties lower a link's utility for selection.
// Touch only the affected entries of the annealer's existing edge table.
struct Guidance{
 int mode=0,ptr=0,touched=0;
 int16_t fines[505][505]{};
 int trials[505]{},rejected[505]{},inside[505]{};
 void signal(const State&s,const Move&m,bool start){
  if(!(mode&65536))return;
  for(int c:{m.a,m.b,m.c+1})if(c>0&&c<N){
   int u=s.p[c-1],v=s.p[c];
   if(inside[u]!=v+1)inside[u]=v+1,trials[u]=rejected[u]=0;
   if(start)++trials[u];else ++rejected[u];
  }
 }
 struct Arc{int a,b;};
 struct Entry{Arc e;float before;};
 Arc trail[1024]{};
 Entry record[1024];
 double spent=0;
 long picks=0,stubborn=0,fixed=0;
 void release(){
  while(touched){
   auto p=record[--touched];
   relief.rebate[p.e.a][p.e.b]=p.before;
  }
 }
 void restart(){
  release();
  fill_n(inside,N,0);
  for(auto& p:trail)fines[p.a][p.b]=0,p={0,0};
 }
 void walk(const State&s,double fraction,double invT){
  release();
  if(!mode||!relief.strength||fraction<(mode&256?.57:mode&512?.12:.31)||fraction>.95)return;
  auto start=elapsed();
  int m=mode&4?32:mode&8?8:16;
  int q=mode&16?1:mode&32?8:3;
  int life=m*q;
  // Raise charges on weak boundaries that persist even when alternatives
  // compete. Once an arc leaves the route, its earlier charges live on for
  // m periods. They are never used to measure incumbents.
  double r=1./scal;
  struct Candidate{double key;int i;};
  Candidate choices[505];
  for(int i=1;i<N;i++){
   int a=s.p[i-1],b=s.p[i];
   auto e=junction[a][b];
   double lost=(res[a]+bid[b]-(e&524287)*.001*s.invQG+(e>>19)*.000002)*r;
   int freq=trust[a];
   double common=double(freq)/16;
   if(mode&4096)common=memory0.strength(a,b);
   if(mode&8192)common=1.-common;
   double raw=(mode&64)?common+.15*lost:.52+lost+.30*common;
   if(mode&128)raw=.26+lost;
   if(mode&1024)raw=(common+.1)*(.46+lost);
   if(mode&2048)raw=.3+lost*common+.05*common;
   if(mode&65536){
    double count=inside[a]==b+1?trials[a]:0;
    double refuse=count?rejected[a]:0;
    double hardness=(.5+refuse)/(1.+count);
    double uncertainty=(refuse+.5)/(refuse+3.);
    if(mode&131072)raw=hardness*uncertainty+.16*lost;
    else if(mode&262144)raw=1.-uncertainty+.1*lost+.16*common;
    else raw=.2*raw+uncertainty*hardness;
    trials[a]>>=1;rejected[a]>>=1;
   }
   choices[i-1]={max(.01,raw)/(1+fines[a][b]),i};
  }
  nth_element(choices,choices+q,choices+N-1,[](auto x,auto y){return x.key>y.key;});
  for(int i=0;i<q;i++){
   int h=choices[i].i,a=s.p[h-1],b=s.p[h];
   ++picks;stubborn+=(fines[a][b]!=0);
   auto& p=trail[ptr];
   if(p.a!=p.b){
    fixed+=s.at(s.pos[p.a]+1)!=p.b;
    --fines[p.a][p.b];
   }
   p={a,b};++fines[a][b];
   if(++ptr>=life)ptr=0;
  }
  double effect=(mode&1?.52:mode&2?2.05:1.12);
  double rate=(mode&16384)?.078*scal:1./invT;
  double charge=effect*min(.13*scal,rate)*clamp(10.*(.95-fraction),0.,1.);
  if(mode&32768)charge=-charge;
  for(int i=0;i<life;i++){
   auto e=trail[i];
   if(e.a==e.b)continue;
   auto& x=relief.rebate[e.a][e.b];
   record[touched++]={e,x};x-=charge;
  }
  spent+=elapsed()-start;
 }
} guide;
