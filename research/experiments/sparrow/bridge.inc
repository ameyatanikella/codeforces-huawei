// The new connection u->v need not be made at u or at v. Lift a block
// ending in u and one starting at v and insert the pair at a third gap.
// Charge for the two removals separately and correct their mutual bill.
struct Bridge{
 int mode=0,each=1024,degree=6,width=5;
 long long calls=0,groups=0,tuples=0,eligible=0,proof=0,legal=0,used=0,chains=0,closed=0,records=0;
 double totalGain=0;
 struct Plan{
  int a,b,c,d,k,h,g;
  Move m;
  int residual=0;
  double raw,rank;
 };
 void init(){
  mode=atoi(envs("MODE","0"));
  each=mode&1?256:mode&2?4096:1024;
  degree=mode&4?11:mode&8?3:6;
  width=mode&16?2:mode&32?9:5;
 }
 void show(){
  fprintf(stderr,"bridge %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %.8f\n",calls,groups,tuples,eligible,proof,legal,used,chains,closed,records,totalGain);
 }
 int target(const Plan&z,int i){
  if(z.a<=i&&i<z.b)return z.h+i-z.a;
  if(z.c<=i&&i<z.d)return z.h+(z.b-z.a)+i-z.c;
  return i-(i>=z.b)*(z.b-z.a)-(i>=z.d)*(z.d-z.c)+(i>=z.k)*(z.b-z.a+z.d-z.c);
 }
 bool valid(const State&s,const Plan&z){
  auto test=[&](int a,int b){
   for(int i=a;i<b;i++){
    int v=s.p[i],t=target(z,i);
    for(int p:pred[v])if(target(z,s.pos[p])>=t)return false;
    for(int q:succ[v])if(target(z,s.pos[q])<=t)return false;
   }
   return true;
  };
  return test(z.a,z.b)&&test(z.c,z.d);
 }
 void construct(const State&s,const Plan&z,State&x){
  vector<int> p(N);
  for(int i=0;i<N;i++)p[target(z,i)]=s.p[i];
  x.init(p);
 }
 bool shift(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,double f){
  calls++;
  if(f<(mode&64?.09:mode&128?.61:.29)||f>.971)return false;
  unsigned bits=unsigned(r.next());
  int u=r.range(N);
  if(BADN&&(bits&3)==0)u=BADA[r.range(BADN)];
  else if(na&&(bits&1))u=active[r.range(na)];
  int v=-1;
  if((mode&256)&&recent.count&&r.range(4)){
   int h=r.range(recent.count);v=recent.next[u][h];
   if(v==s.at(s.pos[u]+1))v=recent.next[u][recent.alternative(u,h,bits>>24)];
  }
  if(v<0){
   if((bits&4)&&nr[u]){v=u;u=invQ[v][r.range(1+r.range(min(degree,nr[v])))];}
   else if(PREFN[u])v=PREF[u*24+r.range(1+r.range(min(degree,PREFN[u])))]&65535;
  }
  if(v<0||u==v)return false;
  int b=s.pos[u]+1,c=s.pos[v];
  if(abs(c-b)<2)return false;
  ++groups;
  auto prev=[&](int k){return k?s.p[k-1]:N;};
  auto next=[&](int k){return k==N?N:s.p[k];};
  auto debt=[&](int i,int j){
   if(i==N||j==N)return 0.;
   unsigned e=junction[i][j];
   return res[i]+bid[j]-(e&524287)*.001*s.invQG+(e>>19)*.000002;
  };
  auto after=[&](int i,int j){
   return (i==N||j==N)?0.:debt(i,j);
  };
  double high=-1e30;
  Plan take{};
  double coin=(mode&512?1.62:.82)*coins[r.next()&4095]/invT;
  int q=next(b),rr=prev(c);
  bool rescue=!(mode&1024);
  int cap=mode&2048?1:width;
  for(int x=1;x<=min(b,cap);x++){
   int a=b-x,pa=prev(a),aa=s.p[a];
   if(c<b&&a<=c+1)break;
   ll oa=s.PO[b]-s.PO[a],ia=s.PP[b]-s.PP[a];
   ll da=s.PP[a]*oa-s.PO[a]*ia;
   unsigned left=junction[pa][q]+junction[u][v],old=junction[pa][aa]+junction[u][q];
   double p0=debt(pa,q);
   for(int y=1;y<=min(N-c,cap);y++){
    int d=c+y,end=prev(d),end2=next(d);
    if(c<b&&d>=a)break;
    ll ob=s.PO[d]-s.PO[c],ib=s.PP[d]-s.PP[c];
    ll db=s.PP[c]*ob-s.PO[c]*ib;
    ll mutual=oa*ib-ob*ia;
    unsigned joint=left+junction[rr][end2],prior=old+junction[rr][v]+junction[end][end2];
    int estimate=0;
    double p1=debt(rr,end2);
    auto test=[&](int k){
     if((a<=k&&k<=b)||(c<=k&&k<=d))return;
     ++tuples;
     int h=k-(k>b)*x-(k>d)*y;
     if(WindowPenalty::distance(aa,h)>8||WindowPenalty::distance(v,h+x)>8||WindowPenalty::distance(u,h+x-1)>8||WindowPenalty::distance(end,h+x+y-1)>8)return;
     int l=prev(k),r0=next(k);
     unsigned sum=joint+junction[l][aa]+junction[end][r0],sub=prior+junction[l][r0];
     Move m;
     m.dGi=int(sum&524287)-int(sub&524287);m.dEi=int(sum>>19)-int(sub>>19);
     m.dC=da+db+s.PO[k]*(ia+ib)-s.PP[k]*(oa+ob)+(1+(a<c)-(k<c)-(a<k))*mutual;
     double raw=coin+deltaF(s,m,1,price);
     double credit=0.;
     int sg=0;
     if(rescue){
      double p2=after(l,aa),p3=after(end,r0);
      double w=max({p0,p1,p2,p3});
      sg=w==p0?0:w==p1?1:w==p2?2:3;
      credit=clamp((mode&4096?.98:.8)*w,0.,1.1*scal);
     }
     double limit=max(0.,high);
     if(!(mode&65536)&&raw+credit+pressure*w.total<=limit)return;
     ++eligible;
     Plan t{a,b,c,d,k,h,sg,m};
     int diff=0;bool ok=true;
     if(!w.freeAll){
      diff=-w.total;
      int i=0;
      auto reject=[&](int z){return !(mode&65536)&&raw+credit-pressure*z<=limit;};
      while(i<N&&ok){
       int j;
       if(i==a)j=b;
       else if(i==c)j=d;
       else j=min({a>i?a:N,c>i?c:N,k>i?k:N});
       int off=target(t,i)-i;
       if(off)ok=w.run(i,j-1,off,diff,reject);
       else if(w.total)diff+=w.prefix[j]-w.prefix[i];
       i=j;
      }
      if(!ok)return;
     }
     if(mode&65536){
      State z;construct(s,t,z);++proof;
      if(z.Gi!=s.Gi+m.dGi||z.Ei!=s.Ei+m.dEi||z.cost!=s.cost+m.dC)abort();
      int debt=0;
      for(int j=0;j<N;j++)debt+=w.multiplier[z.p[j]]*w.distance(z.p[j],j);
      if(debt!=w.total+diff)abort();
      bool legal=true;for(int u=0;u<N;u++)for(int v:succ[u])if(z.pos[u]>=z.pos[v])legal=false;
      if(valid(s,t)!=legal)abort();
     }
     double gain=raw-pressure*diff;
     double rank=gain+credit;
     if(gain>0)rank+=.3*scal;
     if(rank<=limit||!valid(s,t))return;
     ++legal;
     if(tide.avoid(s,m,gain))return;
     t.raw=gain;t.rank=rank;t.residual=w.total+diff;take=t;high=rank;
    };
    for(int z=0;z<min(nr[aa],degree);z++)test(s.pos[invQ[aa][z]]+1);
    for(int z=0;z<min(PREFN[end],degree);z++)test(s.pos[PREF[24*end+z]&65535]);
    if(mode&8192)for(int z=0;z<3;z++)test(r.range(N+1));
    if(mode&16384){
     for(int t=0;t<min(6,recent.count);t++){
      int f=recent.next[end][t];test(f<0?N:s.pos[f]);
     }
    }
   }
  }
  if(high<=0.)return false;
  State trial;construct(s,take,trial);
  auto restore=[&](State&z,int total){
   w.init(z);w.total=total;
   if(total)for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
  };
  int debt0=w.total;
  restore(trial,take.residual);
  if(take.raw<=0.){
   ++chains;
   int left=take.a?trial.pos[s.p[take.a-1]]+1:0,right=take.c?trial.pos[s.p[take.c-1]]+1:0;
   int bottom=take.h,top=take.h+take.b-take.a+take.d-take.c;
   Move root;
   root.type=3;root.a=left;root.b=right;root.c=take.g==3?top:bottom;
   prevDepth=layers;
   if(!chainStep(trial,w,root,take.raw,price,pressure,layers)){
    restore(s,debt0);return false;
   }
   ++closed;
  }
  totalGain+=trial.F()-s.F();s=std::move(trial);tide.record(s);++used;
  if(!w.total){records+=s.F()>BEST_F;offerBest(s);}
  return true;
 }
} bridge;
