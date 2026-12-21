// Advance the search once for each broken junction. Appending a whole
// unbroken run charges all crossed pairs exactly from the two prefix sums.
HX
struct RunBeam{
 using U=unsigned __int128;
 static constexpr int M=128,W=1024,H=1<<17;
 static inline int first(U x){uint64_t a=x;return a?__builtin_ctzll(a):x?64+__builtin_ctzll(uint64_t(x>>64)):128;}
 static inline U bit(int i){return U(1)<<i;}
 struct Feas{
  U need;
  int low,high;
 };
 Feas range[M][M];
 struct Vertex{
  U rem;
  ll cost;
  double gain,rank;
  int from,j,k,at;
 };
 Vertex beam[22][W],space[H];
 int cell[H]{},epoch=0,used=0,slots[H];
 double join[M][M],left[M],orig[M],slope,unit,bias=.105,jitter=.042;
 int m,off,mode=0,gaps=5,width=320,deg=10,depth=10,hop=3;
 U pref[M],out[M],in[M];
 ll po[M],pp[M];
 double peak=0.;
 int calls=0,wins=0;
 long long tried=0;
 vector<int> winner;
 void prep(const State&s,int l,int r){
  off=l;m=r-l;unit=.001+38*min(.01,s.invQG);slope=s.invQG;
  U pred[M]{};
  for(int i=0;i<=m;i++){
   int x=s.at(l+i-1),y=s.at(l+i);
   orig[i]=(sv(x,y)*slope-.002*rv(x,y))/unit;
   left[i]=.5*(orig[i]+(x<0||y<0?0.:(res[x]-bid[y])/unit));
   po[i]=s.PO[l+i];pp[i]=s.PP[l+i];pref[i]=bit(i)-1;
   if(i<m)for(int u:succ[y]){
    int a=s.pos[u]-l;
    if(a<m)pred[a]|=bit(i);
   }
  }
  for(int i=0;i<=m;i++){
   int x=s.at(l+i-1);U req=0;
   int a=-1000,b=1000;
   for(int j=0;j<=m;j++){
    int y=s.at(l+j);
    join[i][j]=(sv(x,y)*slope-.002*rv(x,y))/unit-left[i]+left[j]-orig[j];
    if(j>=i&&j<m){
     req|=pred[j]&pref[i];
     a=max(a,lo[y]-j-l);b=min(b,hi[y]-j-l);
     range[i][j+1]={req,a,b};
    }
   }
  }
  for(int i=0;i<=m;i++){
   double best[24];int sel[24];
   auto choose=[&](bool rev){
    int n=0;
    for(int j=0;j<=m;j++){
     int p=rev?j:i,q=rev?i:j;
     if(p==q||p==q+1||(!rev&&j==m))continue;
     double v=join[p][q]-.0017*abs(p-q);
     if(n==deg&&v<=best[deg-1])continue;
     int k=min(deg-1,n);
     while(k&&best[k-1]<v)best[k]=best[k-1],sel[k]=sel[k-1],--k;
     sel[k]=j;best[k]=v;n=min(deg,n+1);
    }
    U bits=0;
    for(int h=0;h<n;h++)bits|=bit(sel[h]);
    return bits;
   };
   out[i]=choose(false);in[i]=choose(true);
  }
 }
 void close(const State&s,int d,const Vertex&x){
  double val=x.gain;int last=x.k,pos=x.at;
  if(s.cost+x.cost>B)return;
  for(U h=x.rem;h;){
   int a=first(h),b=first(~(h|pref[a]));
   auto &w=range[a][b];
   if(pos-a<w.low||pos-a>w.high)return;
   val+=join[last][a];last=b;pos+=b-a;h^=pref[b]^pref[a];
  }
  val+=join[last][m];
  if(val<=peak+1.e-10)return;
  int cuts[24][2];auto q=&x;
  for(int i=d;i>0;i--){
   cuts[i][0]=q->j;cuts[i][1]=q->k;
   q=&beam[i-1][q->from];
  }
  vector<int> order=s.p;int k=off+q->at;
  for(int i=1;i<=d;i++)for(int j=cuts[i][0];j<cuts[i][1];j++)order[k++]=s.p[off+j];
  for(U h=x.rem;h;h&=h-1)order[k++]=s.p[off+first(h)];
  double f=(scoreF(order)-s.F())/unit;
  if(f>peak+1.e-10&&validOrder(order)&&fullCost(order)<=B)peak=f,winner=move(order);
 }
 inline void put(const Vertex&v){
  uint64_t h=uint64_t(v.rem)*0xbea225f9eb34556dULL+uint64_t(v.rem>>64)*0x9e3779b185ebca87ULL+v.k*0x9e3779bb1d21c3a1ULL;
  int ix=h>>(64-17);
  if(cell[ix]==epoch){
   if(space[ix].rank>=v.rank)return;
  }else cell[ix]=epoch,slots[used++]=ix;
  space[ix]=v;
 }
 void step(State&s,RNG&rng,int l,int r,double until){
  prep(s,l,r);++calls;
  int size=m-1;
  for(int i=0;i<size;i++)beam[0][i]={pref[m]^pref[i],0,0.,0.,-1,0,i,i};
  peak=0;
  double scale=INV_B/unit,noise=jitter*rng.uni(),fee=bias*(.2+1.5*rng.uni());
  for(int d=1;d<=depth&&size;d++){
   ++epoch;used=0;
   double floor=-1.05;
   for(int i=0;i<size;i++){
    if(!(i&63)&&elapsed()>until)break;
    auto &x=beam[d-1][i];U a=x.rem;if(!a)continue;
    U heads=a&~(a<<1);int base=first(a);
    U starts=((heads|(heads<<1)|out[x.k])&a)&~bit(x.k);
    ll p=0,o=0;int from=0;
    for(;starts;starts&=starts-1){
     int j=first(starts),end=first(~(a|pref[j]));
     int sh=x.at-j;
     auto &t=range[j][j+1];
     if((t.need&a)||sh<t.low||sh>t.high)continue;
     U pre=a&(pref[j]^pref[from]);from=j;
     while(pre){
      int u=first(pre),v=first(~(pre|pref[u]));
      p+=pp[v]-pp[u];o+=po[v]-po[u];pre^=pref[v]^pref[u];
     }
     U ends=(pref[min(end,j+hop)+1]^pref[j+1])|bit(end);
     if(mode&1)ends|=(in[base]&(pref[end+1]^pref[j+1]));
     if((mode&2)&&end>j+1)ends|=bit(end-1);
     double value=x.gain+join[x.k][j];
     for(;ends;ends&=ends-1){
      int k=first(ends);auto &f=range[j][k];
      if((f.need&a)||sh<f.low||sh>f.high)break;
      ++tried;
      ll cost=(po[k]-po[j])*p-(pp[k]-pp[j])*o;
      double net=value-scale*cost;
      if(net<floor)continue;
      U rem=a^(pref[k]^pref[j]);int tm=x.at+k-j;
      U runs=rem&~(rem<<1);
      int g=__builtin_popcountll(uint64_t(runs))+__builtin_popcountll(uint64_t(runs>>64));
      if(g>gaps)continue;
      double rank=net-fee*g;
      int u=first(rem);
      if(u<m){
       if((mode&4)&&u<tm&&tm-u>range[u][u+1].high+1)continue;
       rank+=.2*clamp(join[k][u],-.3,.25);
      }
      if(noise)rank+=noise*shock[rng.next()&65535];
      Vertex state{rem,x.cost+cost,net,rank,i,j,k,tm};
      if(tm==u||!rem)close(s,d,state);
      if(rem&&rank>floor)put(state);
     }
    }
   }
   if(!used)break;
   size=min(width,used);
   if(used>size)nth_element(slots,slots+size,slots+used,[&](int a,int b){return space[a].rank>space[b].rank;});
   for(int i=0;i<size;i++){
    auto &x=beam[d][i]=space[slots[i]];
    close(s,d,x);
   }
   if(elapsed()>=until)break;
  }
  if(peak>0){s.init(winner);offerBest(s);wins++;}
 }
} runbeam;
LX
