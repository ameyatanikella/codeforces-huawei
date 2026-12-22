// Two adjacent directed strings [l,g), [g,k) leave together. The first
// goes just before the head at j, the second after the tail at i. Both
// i and j are outside the evacuated span. This is one 5-opt. There is
// no intermediate penalty, DAG or window requirement between the two.
struct Separating{
 int mode=0,allow=0;double frac=0;
 long tried=0,legal=0,picked=0,direct=0,further=0,checked=0;
 struct Step{
  int l,g,k,i,j,x,y,pay;
  Move m;
  double credit,open,room,score;
  int where(int r)const{
   if(r>=l&&r<k)return r<g?x+r-l:y+r-g;
   return r-(r>=k)*(k-l)+(r>=j)*(g-l)+(r>=i)*(k-g);
  }
  void priceIt(const State&s,double price,double bank,int mode){
   int a=l?s.p[l-1]:N,b=k==N?N:s.p[k];
   int u=s.p[g-1],v=s.p[g],f=s.p[l],t=s.p[k-1];
   int p=s.p[i-1],h=i==N?N:s.p[i],r=j?s.p[j-1]:N,q=s.p[j];
   unsigned A=junction[a][b]+junction[r][f]+junction[t][h];
   unsigned B0=junction[a][f]+junction[r][q]+junction[t][b];
   unsigned C=junction[u][q]+junction[p][v];
   unsigned D=junction[u][v]+junction[p][h];
   m.dGi=int(A&524287)-int(B0&524287)+int(C&524287)-int(D&524287);
   m.dEi=int(A>>19)-int(B0>>19)+int(C>>19)-int(D>>19);
   ll oa=s.PO[g]-s.PO[l],ob=s.PO[k]-s.PO[g],pa=s.PP[g]-s.PP[l],pb=s.PP[k]-s.PP[g];
   auto transport=[&](int z,ll o,ll p){
    int a=z<l?l:k;
    return (s.PO[z]-s.PO[a])*p-(s.PP[z]-s.PP[a])*o;
   };
   m.dC=transport(j,oa,pa)+transport(i,ob,pb)+(i<j?ob*pa-oa*pb:0);
   m.type=5;m.a=min({l,i,j});m.c=max({k,i,j})-1;m.b=g;
   x=j-(j>k)*(k-l)+(i<j)*(k-g);
   y=i-(i>k)*(k-l)+(j<i)*(g-l);
   auto&z=relief.rebate;
   credit=relief.strength?z[a][b]+z[r][f]+z[t][h]+z[u][q]+z[p][v]-z[a][f]-z[t][b]-z[p][h]-z[r][q]-z[u][v]:0.;
   room=bank+deltaF(s,m,1,price)+credit;
   auto loss=[&](int u,int v){
    if(u==N||v==N)return 0.;
    unsigned w=junction[u][v];
    return res[u]+bid[v]-(w&524287)*.001*s.invQG+(w>>19)*.000002-((mode&512)&&relief.strength?z[u][v]:0.);
   };
   open=max({loss(a,b),loss(r,f),loss(t,h),loss(u,q),loss(p,v)});
  }
  bool assess(const State&s,const WindowPenalty&w){
   int amount=-w.before(m);
   for(int r=l;r<k;r++){
    int pos=where(r),u=s.p[r];
    if(!w.freeAll){
     int d=w.distance(u,pos);
     if(d>8)return false;
     amount+=d*w.multiplier[u];
    }
    for(int v:pred[u])if(where(s.pos[v])>=pos)return false;
    for(int v:succ[u])if(where(s.pos[v])<=pos)return false;
   }
   if(!w.freeAll){
    auto no=[](int){return false;};
    for(int p=m.a;p<=m.c;){
     if(p==l){p=k;continue;}
     int q=m.c+1;
     if(p<l)q=min(q,l);
     if(p<i)q=min(q,i);
     if(p<j)q=min(q,j);
     if(!w.run(p,q-1,where(p)-p,amount,no))return false;
     p=q;
    }
   }
   pay=amount;
   return true;
  }
  void verify(const State&s,const WindowPenalty&w)const{
   ll g,e;fullGEi(s.p,g,e);
   if(s.Gi!=g||s.Ei!=e||s.cost!=fullCost(s.p))abort();
   int sum=0;
   for(int i=0;i<N;i++){
    int u=s.p[i];
    if(s.pos[u]!=i||s.PO[i]+O[u]!=s.PO[i+1]||s.PP[i]+PIN[u]!=s.PP[i+1])abort();
    for(int v:succ[u])if(s.pos[v]<=i)abort();
    int d=w.distance(u,i);
    if(!w.freeAll){
     if(d>8||d*w.multiplier[u]!=w.D[i])abort();
     sum+=w.D[i];if(w.total&&w.prefix[i+1]!=sum)abort();
    }
   }
   if(w.total!=sum)abort();
  }
 };
 Step choice[24];
 int saved[24][505];
 void put(State&s,WindowPenalty&w,int d,bool undo){
  auto&q=choice[d];auto&m=q.m;
  int a=m.a,b=m.c+1;int*z=saved[d];
  if(undo)copy(z+a,z+b,s.p.begin()+a);
  else{
   copy(s.p.begin()+a,s.p.begin()+b,z+a);
   for(int r=a;r<b;r++)s.p[q.where(r)]=z[r];
  }
  s.rebuild(a,b-1);
  int e=undo?-1:1;
  s.cost+=e*m.dC;s.Gi+=e*m.dGi;s.Ei+=e*m.dEi;
  s.syncGE();w.update(s,m,e*q.pay);
  if(mode&65536){++checked;q.verify(s,w);}
 }
 bool choose(State&s,WindowPenalty&w,int g,int depth,double bank,double price,double pressure){
  int u=s.p[g-1],v=s.p[g];
  int width=(mode&2)?4:(mode&4)?1:2;
  int nz=min(nr[v],width),ny=min(PREFN[u],width);
  double top=depth&&!(mode&16)?-extension:0.;
  bool found=false;
  Step trial{};
  trial.g=g;
  for(int group=0;group<((mode&8)?2:1);group++){
   int left=group?min(5,coalBwd[u]):1,right=group?min(5,coalFwd[v]):1;
   if(group&&left+right==2)continue;
   int l=trial.l=g-left,k=trial.k=g+right;
   if(l<0||k>N)continue;
   for(int x=0;x<nz;x++){
    int i=trial.i=s.pos[invQ[v][x]]+1;
    if(i>=l&&i<=k)continue;
    for(int y=0;y<ny;y++){
     int j=trial.j=s.pos[PREF[u*24+y]&65535];
     if(i==j||(j>=l&&j<=k))continue;
     ++tried;
     trial.priceIt(s,price,bank,mode);
     if(trial.room+pressure*w.before(trial.m)+pruneR*scal<=top)continue;
     if(!trial.assess(s,w))continue;
     ++legal;
     auto&m=trial.m;
     if(mode&65536){
      choice[23]=trial;put(s,w,23,false);put(s,w,23,true);
     }
     double gain=trial.score=trial.room-pressure*trial.pay;
     if(gain>0&&tide.avoid(s,m,gain))continue;
     if(gain<=0){
      if(!depth||mode&16)continue;
      gain+=min(pruneR*scal,weightR*trial.open);
     }else gain+=2*scal;
     if(gain<=top)continue;
     array<ll,3> key{s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi};
     int z=depth+1;while(z<=prevDepth&&oldKey[z]!=key)++z;
     if(z<=prevDepth)continue;
     top=gain;choice[depth]=trial;found=true;
    }
   }
  }
  return found;
 }
} splitPair;
