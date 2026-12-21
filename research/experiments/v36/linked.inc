struct Walker{
 int radius=atoi(envs("RADIUS","80")),size=atoi(envs("SIZE","7")),depth=atoi(envs("DEPTH","16"));
 double randp=atof(envs("RANDP","0.09")),space=atof(envs("SPACE","0.39")),price=atof(envs("PRICE","0.32"));
 int count=atoi(envs("COUNT","200")),ttl=atoi(envs("TTL","5")),maxcheck=atoi(envs("MAXCHECK","3"));
 int damp=atoi(envs("DAMP","0")),memory=atoi(envs("MEMORY","1"));
 int step=1;
 ll inspected=0,steps=0,pivots=0,started=0,won=0;
 int bestdepth=0;
 static int taboo[505][505],hit[505][505];
 // Generate every small feasible rotation touching a specified transition.
 // At fixed left boundary, a growing left block tightens its right shift.
 // The analogous fixed right scan follows the same proof with directions swapped.
 template<class F>
 inline void generate(const State&s,int k,int sides,F &f){
  int first=max(0,k-radius),last=min(N,k+radius);
  if(k&&k<N){
   int top=last;
   for(int a=k-1;a>=first;a--){
    top=min(top,k+hi[s.p[a]]-a);
    if(k-a>size)top=min(top,k+size);
    if(top<=k)break;
    for(int c=k+1;c<=top;c++){
     if(c-1-lo[s.p[c-1]]<k-a){top=c-1;break;}
     f(a,k,c);
    }
   }
  }
  if(!sides)return;
  int mx=radius;
  for(int b=k+1;b<last;b++){
   mx=min(mx,hi[s.p[b-1]]-(b-1));
   if(b-k>size)mx=min(mx,size);
   if(mx<=0)break;
   for(int c=b+1;c<=min(last,b+mx);c++){
    if(c-1-lo[s.p[c-1]]<b-k)break;
    f(k,b,c);
   }
  }
  mx=radius;
  for(int b=k-1;b>first;b--){
   mx=min(mx,b-lo[s.p[b]]);
   if(k-b>size)mx=min(mx,size);
   if(mx<=0)break;
   for(int a=b-1;a>=max(first,b-mx);a--){
    if(hi[s.p[a]]-a<k-b)break;
    f(a,b,k);
   }
  }
 }
 // Rank adjacent exchanges using the exact token bill and a tangent to log quality.
 void search(State &anchor,RNG&rng,double stop){
  if(anchor.p.empty()||N<3)return;
  const double unit=.001+38*min(.01,anchor.invQG);
  vector<pair<double,Move>>starts;
  State s=anchor;
  int repeat=1;
  while(elapsed()<stop){
   s=anchor;
   double init=anchor.F();
   starts.clear();
   auto seed=[&](int a,int b,int c){
    Move h;h.a=a;h.b=b;h.c=c-1;deltaBlock(s,h);
    double d=deltaF(s,h,1);
    if(d<-unit*2.5||!precedenceBlock(s,h))return;
    int x=a?s.p[a-1]:N,y=s.p[b-1],z=s.p[c-1],u=s.p[a],v=s.p[b],w=c==N?N:s.p[c];
    auto wgt=[&](int i,int j){
     return i==N||j==N?0.:res[i]+bid[j]-sv(i,j)*s.invQG+.002*rv(i,j);
    };
    double q=d+price*max({wgt(x,v),wgt(y,w),wgt(z,u)});
    if(memory)q-=min(.8,.15*hit[u][v])*unit;
    starts.push_back({q+space*unit*shock[rng.next()&65535],h});
   };
   for(int k=1;k<N;k++){
    generate(s,k,0,seed);if(!(k&31)&&elapsed()>=stop)return;
   }
   if(starts.empty())return;
   int num=min(count,(int)starts.size());
   partial_sort(starts.begin(),starts.begin()+num,starts.end(),[](const auto&a,const auto&b){return a.first>b.first;});
   for(int u=0;u<num;u++){
    if(elapsed()>=stop)return;
    step+=ttl+2;
    s=anchor;
    auto h=starts[u].second;
    started++;
    int x=s.p[h.a],y=s.p[h.b];
    hit[x][y]++;
    double val=init;
    for(int it=0;it<depth;it++,step++){
     int l=h.a,m=h.a+h.c+1-h.b,r=h.c+1;
     for(int j:{l,h.b,r})taboo[j?s.p[j-1]:N][j<N?s.p[j]:N]=step+ttl;
     applyMove(s,h);steps++;
     val=s.F();
     if(val>init+1.e-12){
      if(!validOrder(s.p)||s.cost!=fullCost(s.p)||s.cost>B)abort();
      anchor=s;offerBest(s);won++;bestdepth=max(bestdepth,it+1);
      break;
     }
     if(val<init-3*unit)break;
     double top=-10.,eta=randp*unit;
     Move take;
     auto next=[&](int a,int b,int c){
      inspected++;
      int x=a?s.p[a-1]:N,y=s.p[b-1],z=s.p[c-1],p=s.p[a],q=s.p[b],t=c==N?N:s.p[c];
      uint32_t A=junction[x][q]+junction[y][t]+junction[z][p],D=junction[x][p]+junction[y][q]+junction[z][t];
      int g=int(A&524287)-int(D&524287),e=int(A>>19)-int(D>>19);
      ll C=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);
      double d=g*.001*s.invQG-e*.000002-C*INV_B;
      if(d<top-eta*10-price*unit*1.6||C+s.cost>B)return;
      bool tabu=max({taboo[x][q],taboo[y][t],taboo[z][p]})>=step;
      if(tabu&&val+d<=init+1e-12)return;
      auto gap=[&](int i,int j){
       return i==N||j==N?0.:res[i]+bid[j]-sv(i,j)*s.invQG+.002*rv(i,j);
      };
      double rank=d;
      if(price&&val+d<init-1e-9)rank+=price*max({gap(x,q),gap(y,t),gap(z,p)});
      rank+=eta*shock[rng.next()&65535];
      if(val+d>init+1.e-12)rank+=unit*5;
      if(rank<=top)return;
      Move v;v.a=a;v.b=b;v.c=c-1;v.dGi=g;v.dEi=e;v.dC=C;
      if(!precedenceBlock(s,v))return;
      if(tabu&&val+deltaF(s,v,1)<=init+1e-12)return;
      top=rank;take=v;
     };
     int a[3]={l,m,r};
     auto gap=[&](int i){
      if(!i||i==N)return -10.;
      int x=s.p[i-1],y=s.p[i];
      return res[x]+bid[y]-sv(x,y)*s.invQG+.002*rv(x,y);
     };
     if(maxcheck<3){
      if(gap(a[0])<gap(a[1]))swap(a[0],a[1]);
      if(gap(a[1])<gap(a[2]))swap(a[1],a[2]);
      if(gap(a[0])<gap(a[1]))swap(a[0],a[1]);
     }
     for(int i=0;i<maxcheck;i++){generate(s,a[i],1,next);pivots++;}
     if(!take.b)break;
     h=take;
     if(!(it&7)&&elapsed()>stop)return;
    }
    if(init!=anchor.F())break;
   }
   if(damp&&++repeat%damp==0)for(int i=0;i<N;i++)for(int j=0;j<N;j++)hit[i][j]/=2;
  }
 }
};
int Walker::taboo[505][505],Walker::hit[505][505];
