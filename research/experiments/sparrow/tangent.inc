// Sampling is for a local data run only. On a fraction of non-archive
// choices, request an arc uniformly from its entire shortlist. Given
// a successful transition, save that choice and random control choices
// from the same list. None of the recorded features look past refresh.
struct Tangent{
 static constexpr int K=36,S=6;
 struct Features{float x[K];int entry;};
 struct Row{Features f[24];int n;} catalog[505];
 struct Example{int arm,installed,held,late;float fraction,delta,oldRank,age;float x[S][K];};
 struct Wait{int a,b,then;Example e;};
 Wait w[4096];int head=0,tail=0;
 FILE*file=nullptr;
 int refreshed[505]{},trials=0,emitted=0;
 RNG r{12135821};
 double f=0,before=0,unit=1;
 int it=0,ac=0,x=-1,y=0,h=0,kind=0;
 void clear(){for(auto &z:catalog)z.n=0;}
 void draw(const State&s,int a,int&e,int branch){
  const auto&z=catalog[a];
  if(!file||z.n<S||f<.019||f>.964||r.range(6))return;
  h=r.range(z.n);kind=branch;
  e=z.f[h].entry;
  x=a;y=e&65535;before=s.F();unit=.001+38*s.invQG;
  ++trials;
 }
 void finish(const State&s,int accepted){
  if(x>=0&&accepted!=ac){
   const auto &z=catalog[x];
   if(tail-head>=4095)abort();
   auto &p=w[tail++%4096];
   p.a=mirrored?y:x;p.b=mirrored?x:y;p.then=accepted;
   auto &t=p.e;
   t.arm=kind;t.installed=s.at(s.pos[x]+1)==y;t.held=t.late=-1;
   t.fraction=f;t.delta=(s.F()-before)/unit;t.oldRank=h;t.age=it-refreshed[x];
   unsigned used=0;
   for(int j=0;j<S;j++){
    int k=h;
    while(used&(1u<<k))k=r.range(z.n);
    used|=1u<<k;
    copy_n(z.f[k].x,K,t.x[j]);
   }
  }
  x=-1;ac=accepted;
 }
 void step(const State&s,int accepted,int iter,double frac){
  f=frac;it=iter;
  if(!file)return;
  for(int j=head;j<tail;j++){
   auto &p=w[j%4096];if(accepted-p.then<128)break;
   if(p.e.held>=0&&accepted-p.then<1152)continue;
   int a=p.a,b=p.b;if(mirrored)swap(a,b);
   int hits=s.at(s.pos[a]+1)==b;
   if(p.e.held<0)p.e.held=hits;
   if(accepted-p.then>=1152){
    if(j!=head)abort();
    p.e.late=hits;
    if(fwrite(&p.e,sizeof(Example),1,file)!=1)abort();
    ++head;++emitted;
   }
  }
 }
} tangent;
