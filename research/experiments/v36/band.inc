// A beam over arbitrary ordered prefixes of up to 126 variable-size pieces.
// For reverse sweeps, reverse the piece list, transpose the connections,
// and exchange output tokens and input price in the pair bill.
struct Band{
 using U64=uint64_t;
 struct Mask{
  U64 a,b;
  Mask operator&(Mask x)const{return {a&x.a,b&x.b};}
  Mask operator|(Mask x)const{return {a|x.a,b|x.b};}
  void mark(int k){(k<64?a:b)|=1ULL<<(k&63);}
  void del(int k){(k<64?a:b)&=~(1ULL<<(k&63));}
  int first()const{return a?__builtin_ctzll(a):64+__builtin_ctzll(b);}
  int pop(){if(a){int i=__builtin_ctzll(a);a&=a-1;return i;}int i=__builtin_ctzll(b)+64;b&=b-1;return i;}
  bool has(int k)const{return ((k<64?a:b)>>(k&63))&1;}
  int count()const{return __builtin_popcountll(a)+__builtin_popcountll(b);}
  operator bool()const{return a||b;}
 };
 static Mask prefix(int i){
  return {i<64?(1ULL<<i)-1:~0ULL,i<=64?0ULL:(1ULL<<(i-64))-1};
 }
 static constexpr int M=128,H=1<<16,W=2048,K=24;
 struct Job{
  int at,to,early,late,from,last,len,idx,deadline;
  ll o,p;
  Mask pred,pref;
 };
 struct Line{
  Mask rem,due;int tm,last;unsigned hash;double value,rank;
 };
 struct Ed{double f;unsigned code;int src;short job,groups;bool operator<(const Ed&x)const{return f>x.f;}};
 struct Back{short father,job;};
 int width=atoi(envs("WIDTH","256")),degree=atoi(envs("DEG","11")),span=atoi(envs("LEN","100")),cap=atoi(envs("CAP","6")),group=atoi(envs("GROUP","2"));
 int dr=atoi(envs("DR","2")),kind=atoi(envs("KIND","0")),shrink=atoi(envs("SHRINK","1"));
 double fee=atof(envs("TOLL",".19")),noise=atof(envs("JITTER",".055")),tilt=atof(envs("TILT",".25")),future=atof(envs("FUTURE","0")),sub=atof(envs("SUB","0")),alpha0=atof(envs("ALPHA",".8")),disp=atof(envs("DISP",".12"));
 int generation=0,tab[H]={},loc[H],own[505],by[M],dueOrder[M],units;
 unsigned key[M];
 double value[M][M],share[M],prior[M],slope,unit;
 ll po[M],pp[M];int pi[M];
 Job job[M];Ed pool[W*(K+M/2+3)];Line front[W],after[W];Back route[M][W];
 ll calls=0,visits=0,checked=0,joined=0,won=0;
 Band(){RNG gen(212733);for(auto&x:key)x=gen.next();}
 double w(int a,int b)const{uint32_t e=junction[a][b];return (e&524287)*slope-(e>>19)*.000002;}
 void prepare(const State&s,RNG&rng,int l,int r,bool rev){
  unit=.001+38*min(.01,s.invQG);slope=s.invQG*.001;
  double f=tilt;int m=0;
  fill_n(own,N,-1);
  for(int i=l;i<r;){
   int j=i+1;
   while(j<r&&j-i<group&&(r-j>M-3-m||rng.range(8)<3)){
    int a=s.p[j-1],b=s.p[j];
    double loss=res[a]+bid[b]-w(a,b);
    if(r-j<=M-3-m&&loss>unit*f)break;
    ++j;
   }
   Job&z=job[m++];z.at=i;z.to=j;i=j;
  }
  units=m;
  if(rev)reverse(job,job+m);
  po[0]=pp[0]=pi[0]=0;
  for(int i=0;i<m;i++){
   auto&z=job[i];int a=z.at,b=z.to;
   int low=0,high=N;
   for(int k=a;k<b;k++){
    int u=s.p[k];own[u]=i;low=max(low,lo[u]-k+a);high=min(high,hi[u]-k+a);
   }
   z.len=b-a;z.early=rev?r-high-z.len:low-l;z.late=rev?r-low-z.len:high-l;
   z.o=s.PO[b]-s.PO[a];z.p=s.PP[b]-s.PP[a];if(rev)swap(z.o,z.p);
   z.from=s.p[rev?b-1:a];z.last=s.p[rev?a:b-1];
   po[i+1]=po[i]+z.o;pp[i+1]=pp[i]+z.p;pi[i+1]=pi[i]+z.len;
   dueOrder[i]=i;
  }
  sort(dueOrder,dueOrder+m,[&](int i,int j){return job[i].late<job[j].late;});
  for(int i=0;i<m;i++)job[dueOrder[i]].deadline=i;
  int before=l?s.p[l-1]:N,next=r<N?s.p[r]:N;
  job[m].last=rev?next:before;job[m].from=rev?before:next;
  auto arc=[&](int a,int b){return rev?w(b,a):w(a,b);};
  for(int a=0;a<=m;a++){
   int u=job[a].last,b=a==m?0:a+1,v=job[b].from;
   double z=arc(u,v);prior[b]=z;share[a]=(u==N||v==N)?z*.5:((1-alpha0)*.5*(z+(rev?bid[u]-res[v]:res[u]-bid[v]))+alpha0*(rev?bid[u]:res[u]));
  }
  for(int i=0;i<=m;i++){
   Job&d=job[i];d.pref={};d.pred={};
   if(i<m)for(int k=d.at;k<d.to;k++){
    int v=s.p[k];for(int a:(rev?succ[v]:pred[v]))if(own[a]>=0&&own[a]!=i)d.pred.mark(own[a]);
   }
   double rank[K];int nn=0,ind[K];int k=i==m?0:i+1;
   for(int j=0;j<=m;j++){
    double delta=value[i][j]=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];
    if(j==m||j==i||j==k)continue;
    double z=delta-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));
    if(nn==degree&&rank[nn-1]>=z)continue;
    int t=min(nn,degree-1);
    while(t&&rank[t-1]<z)rank[t]=rank[t-1],ind[t]=ind[t-1],--t;
    rank[t]=z;ind[t]=j;nn=min(nn+1,degree);
   }
   for(int j=0;j<nn;j++)d.pref.mark(ind[j]);
  }
 }
 void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){
  prepare(s,rng,l,r,rev);
  int m=units;
  Line*x=front,*y=after;
  x[0]={prefix(m),prefix(m),0,m,0,0,0};
  int n=1,best=-1,ix=0;double high=1.e-12;
  double ev=fee*unit*(.4+1.2*rng.uni()),eta=noise*unit*1.7*rng.uni();
  for(int k=0;k<m&&n;k++){
   if(!(k&3)&&elapsed()>stop)break;
   int num=0;generation++;
   Mask suffix={~prefix(k+1).a&prefix(m).a,~prefix(k+1).b&prefix(m).b};
   for(int j=0;j<n;j++){
    auto&t=x[j];Mask a=t.rem;
    int w=dueOrder[t.due.first()],expires=job[w].late,at=t.tm;
    if(expires<at)continue;
    int v=t.last;
    Mask heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
    int gaps=heads.count();
    Mask choices=(heads|job[v].pref)&a;
    int base=heads.first();
    if(base+1<m&&a.has(base+1))choices.mark(base+1);
    if(expires==at)choices={},choices.mark(w);
    while(choices){
     int i=choices.pop();auto&z=job[i];
     if(z.early>at||z.late<at||(i!=w&&expires<at+z.len)||(z.pred&a))continue;
     int g=gaps+int(i&&a.has(i-1))+int(a.has(i+1))-1;
     if(g>cap)continue;
     checked++;
     // Unplaced positions smaller than i form disjoint runs.
     ll C=0;
     if(i!=base){
      Mask b=a&prefix(i);
      while(b){
       int u=b.first();int e;
       if(u<64){
        U64 bits=(~b.a)&(~0ULL<<u);
        if(bits){e=__builtin_ctzll(bits);b.a&=(~0ULL<<e);}
        else{e=64;b.a=0;}
       }else{
        U64 bits=(~b.b)&(~0ULL<<(u-64));
        e=64+__builtin_ctzll(bits);b.b&=(~0ULL<<(e-64));
       }
       C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;
      }
     }
     double d=t.value+value[v][i]-C*INV_B;
     unsigned h=t.hash^key[i];int b=(h+key[i]*13585u)>>16;
     if(tab[b]==generation&&pool[loc[b]].code==h&&pool[loc[b]].job==i){
      Ed&c=pool[loc[b]];
      if(d>c.f)c.src=j,c.f=d;
      continue;
     }
     tab[b]=generation;loc[b]=num;
     pool[num++]={d,h,j,(short)i,(short)g};
    }
   }
   visits+=n;
   // Rank only temporary labels. Recover the unaltered score on promotion.
   for(int j=0;j<num;j++){
    auto&c=pool[j];auto&t=x[c.src];int i=c.job;
    double q=c.f-ev*c.groups+eta*shock[rng.next()&65535];
    if(sub&&i!=(t.last==m?0:t.last+1))q+=sub*unit;
    if(future&&c.groups){
     Mask a=t.rem;a.del(i);
     int p=a.first();
     q+=future*max(-unit,min(.5*unit,value[i][p]));
    }
    c.f=q;
   }
   n=min(num,width);
   if(num>n)nth_element(pool,pool+n,pool+num);
   for(int j=0;j<n;j++){
    auto &c=pool[j];int i=c.job;auto&z=job[i];auto&t=y[j];t=x[c.src];
    route[k][j]={(short)c.src,(short)i};
    // Retrieve the unperturbed transition from its source.
    ll C=0;
    for(Mask b=t.rem&prefix(i);b;){
     int u=b.first(),e;
     if(u<64){
      U64 bits=(~b.a)&(~0ULL<<u);
      if(bits){e=__builtin_ctzll(bits);b.a&=(~0ULL<<e);}else{e=64;b.a=0;}
     }else{U64 bits=(~b.b)&(~0ULL<<(u-64));e=64+__builtin_ctzll(bits);b.b&=(~0ULL<<(e-64));}
     C+=(pp[e]-pp[u])*z.o-(po[e]-po[u])*z.p;
    }
    t.value+=value[t.last][i]-C*INV_B;
    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;
    if(t.rem.a==suffix.a&&t.rem.b==suffix.b){
     double val=t.value+value[i][k+1];joined++;
     if(val>high)high=val,best=k,ix=j;
    }
   }
   swap(x,y);
  }
  calls++;
  if(best>=0){
   int ids[M];for(int k=best;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}
   auto p=s.p;
   int a=rev?r-pi[best+1]:l;
   for(int k=0;k<=best;k++){
    auto&z=job[ids[rev?best-k:k]];
    for(int j=z.at;j<z.to;j++)p[a++]=s.p[j];
   }
   if(!validOrder(p))abort();
   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;
  }
 }
 void apply(State&s,RNG&rng,double stop){
  while(elapsed()<stop){
   int a=min({126,N,span/2+rng.range(span)});
   int l=rng.range(N-a+1);
   if(rng.range(5)==0)l=rng.range(2)?0:N-a;
   scan(s,rng,l,l+a,dr==2?rng.range(2):dr,stop);
  }
 }
};
