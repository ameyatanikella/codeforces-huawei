// Grow a contiguous subpath from the inside of the new permutation. The
// unplaced set has not yet been split into the jobs before and after it.
struct Ray{
 U64 rem,pred,succ;
 int l,r,x,y;
 ll out,in,internal;
 double links;
};
struct Offer{
 double fit;
 unsigned hash;
 int par,id,left,at;
};
struct Root{short parent,id;};
static constexpr int S=64;
Ray rays[2][W];Offer offers[W*64];Root saved[S][W];
U64 before0[S],after0[S],reverse0[S],all;
U64 needL[505],needR[505],first[505],limit[505];
ll ao[505],ap[505],acc[505],rest0[S];
int startId[505],finishId[505],physical[505],span0;
int schedule=atoi(envs("PLAN","0")),chunk=atoi(envs("CHUNK","2"));
double miss=atof(envs("MISSING",".035")),weight0=atof(envs("COST","1")),inverse;
ll roots=0,expansions=0,closures=0;
int offset=0;
ll inside(int i,int j){
 return acc[j]-acc[i]-ao[i]*(ap[j]-ap[i])+ap[i]*(ao[j]-ao[i]);
}
ll field0(int i,int j){
 return inside(i,j)+(ao[i]+ao[j]-ao[span0])*(ap[j]-ap[i])-(ap[i]+ap[j]-ap[span0])*(ao[j]-ao[i]);
}
double optimistic(const Ray&t){
 // D(S) - sum_i(lambda_i) + D(prefix,S) + D(S,suffix) + D(original interval).
 // Equal to twice the exact cost change when the interval members match.
 return (t.internal+(ao[t.l]+ao[t.r]-ao[span0])*t.in
                      -(ap[t.l]+ap[t.r]-ap[span0])*t.out+inside(t.l,t.r))*inverse;
}
static U64 bit(int i){return 1ULL<<i;}
static int pop(U64&u){int j=__builtin_ctzll(u);u&=u-1;return j;}
static int cnt(U64 a){return __builtin_popcountll(a);}
void setupRay(const State&s,RNG&rng,int l,int r){
 prepare(s,rng,l,r,false);
 int m=units;span0=r-l;all=bit(m)-1;inverse=INV_B*.5/unit;
 ao[0]=ap[0]=acc[0]=0;
 for(int i=0;i<span0;i++){
  int v=s.p[l+i];
  physical[i]=own[v];
  ao[i+1]=ao[i]+O[v];ap[i+1]=ap[i]+PIN[v];
  acc[i+1]=acc[i]+ao[i]*PIN[v]-ap[i]*O[v];
 }
 fill_n(needL,span0+1,0);fill_n(needR,span0+1,0);
 fill_n(startId,span0+1,-1);fill_n(finishId,span0+1,-1);
 fill_n(after0,m,0);
 for(int i=0;i<m;i++){
  Job&t=job[i];startId[pi[i]]=i;finishId[pi[i+1]]=i;
  rest0[i]=-field0(pi[i],pi[i+1]);
  U64 q=t.pred.a;before0[i]=q;
  while(q)before0[i]|=before0[pop(q)];
  q=before0[i];while(q)after0[pop(q)]|=bit(i);
  if(t.late<span0)needL[t.late+1]|=bit(i);
  if(t.early+t.len>0)needR[t.early+t.len-1]|=bit(i);
  double rank0[K];int ids[K],n=0;reverse0[i]=0;
  for(int j=0;j<m;j++)if(i!=j&&i!=j+1){
   double z=value[j][i]-disp*.014*abs(pi[j+1]-pi[i]);
   if(n==degree&&z<=rank0[n-1])continue;
   int a=min(n,degree-1);while(a&&z>rank0[a-1])rank0[a]=rank0[a-1],ids[a]=ids[a-1],--a;
   rank0[a]=z;ids[a]=j;n=min(n+1,degree);
  }
  for(int j=0;j<n;j++)reverse0[i]|=bit(ids[j]);
 }
 for(int i=1;i<=span0;i++)needL[i]|=needL[i-1];
 for(int i=span0;i-->0;)needR[i]|=needR[i+1];
}
Ray addRay(const Ray&s,int i,int left,int at){
 auto&z=job[i];U64 a=s.rem^bit(i);
 int x=left||s.x<0?i:s.x,y=!left||s.y<0?i:s.y;
 ll inv=z.o*s.in-z.p*s.out;
 return {a,(s.pred|before0[i])&a,(s.succ|after0[i])&a,
  left||s.x<0?at:s.l,!left||s.y<0?at+z.len:s.r,x,y,s.out+z.o,s.in+z.p,
  s.internal+rest0[i]+(left?inv:-inv),
  s.links+(s.x<0?0.:left?value[i][s.x]:value[s.y][i])};
}
double priorFit=0;
void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){
 setupRay(s,rng,l,r);int m=units;
 Ray*x=rays[0],*y=rays[1];x[0]={all,0,0,0,0,-1,-1,0,0,0,0.};
 int n=1,win=-1,item=-1,par=-1,beg=-1,end=-1,step=1+rng.range(chunk);
 int pivot=rng.range(5)?(span0/5+rng.range(max(1,span0*3/5))):rng.range(span0);
 double high=1e-11,ev=fee*(.4+1.2*rng.uni()),eta=noise*1.7*rng.uni();
 for(int i=0;i<4096;i++)noise0[i]=eta*shock[rng.next()&65535];
 for(int k=0;k<m&&n;k++){
  if(!(k&3)&&elapsed()>stop)break;
  int num=0;generation++;int start=n;
  bool toward=(schedule==1?rng.range(2):((max(k-1,0)/step+rev)&1));
  double bestFit=-1.e30;
  for(int j=0;j<start;j++){
   const Ray&a=x[j];U64 u=a.rem;
   auto grow=[&](int i,int h,int left){
    Job&z=job[i];
    if(h<z.early||h>z.late)return;
    if(((left?a.succ:a.pred)&bit(i)))return;
    auto q=addRay(a,i,left,h);
    if(q.l<0||q.r>span0)return;
    U64 before=q.pred|(needL[q.r]&q.rem);
    U64 after=q.succ|(needR[q.l]&q.rem);
    if((before&after)||cnt(before)>q.l||cnt(after)>span0-q.r)return;
    int gaps=cnt(q.rem&~(q.rem<<1));
    if(gaps>cap+1)return;
    expansions++;
    int b=startId[q.l],e=finishId[q.r];
    double fee0=optimistic(q);
    if(b>=0&&e>=0&&(bit(e+1)-bit(b))==(all^q.rem)){
     closures++;
     double gain=q.links-fee0+value[b?b-1:m][q.x]+value[q.y][e+1];
     if(gain>high){
      high=gain;beg=b;end=e;win=k;item=left?-i-1:i;par=j;
     }
    }
    int first=physical[q.l],last=physical[q.r-1];
    int unresolved=cnt(q.rem&(bit(last+1)-bit(first)));
    double fit=q.links-weight0*fee0-ev*(max(1,gaps)-1)-miss*unresolved+noise0[rng.next()&4095];
    unsigned tag=unsigned((q.rem*0xbf58476d1ce4e5b9ULL)>>32)^(q.x*0xa76afc5du+q.y*0x19294733u+q.l*0x950a482du);
    int t=tag>>16,v;
    if(tab[t]==generation&&offers[loc[t]].hash==tag){
     v=loc[t];
     if(offers[v].fit>=fit)return;
    }else{tab[t]=generation;v=loc[t]=num++;}
    offers[v]={fit,tag,j,i,left,h};bestFit=max(bestFit,fit);
   };
   if(!k){
    roots+=span0;
    for(int i=0;i<m;i++)for(int d=0;d<job[i].len;d++)grow(i,pivot-d,0);
   }else{
    int left=toward;
    if(schedule==2)left=a.l>span0-a.r;
    if(schedule==3)left=cnt(a.pred)>cnt(a.succ)?1:cnt(a.pred)<cnt(a.succ)?0:left;
    if(schedule==4)left=rev;
    if(!a.l)left=0;else if(a.r==span0)left=1;
    U64 heads=left?u&~(u>>1):u&~(u<<1);
    U64 next=(heads|(left?reverse0[a.x]:job[a.y].pref.a)|bit(physical[left?a.l-1:a.r]))&u;
    if(sweepAll)next=u;
    while(next){
     int i=pop(next);grow(i,left?a.l-job[i].len:a.r,left);
    }
   }
  }
  n=min(num,width);
  if(num>width){
   int counts[256]={},smallest=0,limit0=width;
   for(int i=0;i<num;i++){int b=int(clamp((bestFit-offers[i].fit)*104.,0.,255.));counts[b]++;cutbin[i]=b;}
   while(smallest<255&&counts[smallest]<limit0)limit0-=counts[smallest++];
   int e=0;
   for(int i=0;i<num&&e<n;i++)if(cutbin[i]<smallest||(cutbin[i]==smallest&&--limit0>=0))offers[e++]=offers[i];
   if(e!=n)abort();
  }
  for(int j=0;j<n;j++){
   Offer&t=offers[j];saved[k][j]={(short)t.par,short(t.left?-t.id-1:t.id)};
   y[j]=addRay(x[t.par],t.id,t.left,t.at);
  }
  visits+=start;swap(x,y);
 }
 calls++;
 priorFit=high*unit;
 if(win<0)return;
 int ids[2*S],a=S,b=S;ids[b++]=item<0?-item-1:item;
 bool was=item<0;
 // Backtrace sees the two sides in opposite order. Keep a list of
 // emissions and decode the side of each addition chronologically.
 int seq[S];seq[win]=item;
 for(int k=win;k-->0;){auto z=saved[k][par];seq[k]=z.id;par=z.parent;}
 a=b=S;
 for(int k=0;k<=win;k++)if(seq[k]<0)ids[--a]=-seq[k]-1;else ids[b++]=seq[k];
 auto p=s.p;int pos=l+pi[beg];
 for(int i=a;i<b;i++){
  Job&z=job[ids[i]];
  for(int t=z.at;t<z.to;t++)p[pos++]=s.p[t];
 }
 if(pos!=l+pi[end+1]||!validOrder(p))abort();
 State tmp;tmp.init(p);
 if(abs(priorFit-((tmp.Gi-s.Gi)*.001*s.invQG-.000002*(tmp.Ei-s.Ei)-(tmp.cost-s.cost)*INV_B))>2.e-8)abort();
 if(tmp.cost<=B&&tmp.F()>s.F()+1.e-12)s=tmp,offerBest(s),won++;
}
int sweepAll=atoi(envs("SWEEP","0"));
