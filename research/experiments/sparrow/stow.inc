// Keep two blocks deferred and emit either one of them or the next
// unseen block. At a fixed frontier and deferred pair, both the number
// of places used and the tokens accumulated are independent of order.
struct Stow{
 static constexpr int H=58;
 static constexpr double fail=-1.e22;
 struct Block{int l,r,a,b,lo,hi;ll o,p;};
 struct V{double f[3];};
 Block block[505];
 V row[2][H][H];
 unsigned char way[505][H][H];
 bool need[505][505];
 double edge[505][505];
 RNG rng{9731529};
 int mode=0,step=0;
 long calls=0,done=0,changed=0,improved=0,total=0,cells=0,checks=0;
 double benefit=0,spent=0;
 void start(){mode=atoi(envs("MODE","0"));}
 void show(){
  fprintf(stderr,"stow %d %ld %ld %ld %ld %ld %ld %ld %.9f %.7f\n",mode,calls,done,changed,improved,total,cells,checks,benefit,spent);
 }
 void scan(const State&s,int width,int run,bool rev,double until){
  int original[505],id[505],n=0;
  ll po[505]{};
  for(int k=0;k<N;k++)original[k]=s.p[rev?N-1-k:k];
  for(int i=0;i<N;){
   int j=min(N,i+1+rng.range(run));
   auto&h=block[n];
   h={i,j,original[i],original[j-1],0,N,0,0};
   for(int k=i;k<j;k++){
    int a=original[k];id[a]=n;
    h.o+=rev?PIN[a]:O[a];h.p+=rev?O[a]:PIN[a];
    h.lo=max(h.lo,(rev?N-1-hi[a]:lo[a])+i-k);
    h.hi=min(h.hi,(rev?N-1-lo[a]:hi[a])+i-k);
   }
   po[n+1]=po[n]+h.o;i=j;n++;
  }
  if(n<3)return;
  block[n].l=N;
  double slope=s.invQG;
  for(int i=0;i<n;i++){
   int l=max(0,i-width-1),r=min(n,i+width+2);
   fill(need[i]+l,need[i]+r,false);
   for(int j=l;j<r;j++){
    int a=block[i].b,b=block[j].a;
    if(rev)swap(a,b);
    edge[i][j]=slope*sv(a,b)-.002*rv(a,b);
   }
  }
  for(int i=0;i<N;i++)for(int j:succ[i]){
   int u=id[i],v=id[j];
   if(rev)swap(u,v);
   if(u!=v)need[v][u]=true;
  }
  double ref=0;
  for(int k=0;k<n;k++)ref+=(k?edge[k-1][k]:0.)-double(po[k])*block[k].p*INV_B;
  for(int i=n;i>=2;--i){
   if(!(i&7)&&elapsed()>until)return;
   auto&line=row[i&1];auto&next=row[1-(i&1)];
   for(int x=2;x<=min(i,width);++x){
    int a=i-x;
    for(int y=1;y<x;y++){
     int b=i-y;
     ll prior=po[i]-block[a].o-block[b].o;
     int pos=block[i].l+block[a].l-block[a].r+block[b].l-block[b].r;
     unsigned char &arc=way[i][x][y];arc=0;
     auto&dest=line[x][y];dest={fail,fail,fail};
     ++cells;
     auto put=[&](int j,int u,int v,int which){
      const auto&h=block[j];
      if(pos<h.lo||pos>h.hi)return;
      double val=-double(prior)*h.p*INV_B;
      if(i==n){
       const auto&g=block[u];
       int end=N+g.l-g.r;
       if(end>=g.lo&&end<=g.hi)dest.f[which]=val+edge[j][u]-double(prior+h.o)*g.p*INV_B;
       return;
      }
      const V&t=next[i+1-u][i+1-v];
      double z=t.f[0]+edge[j][u],q=t.f[1]+edge[j][v];
      int w=0;
      if(q>z)z=q,w=1;
      if(i+1<n&&(q=t.f[2]+edge[j][i+1])>z)z=q,w=2;
      dest.f[which]=val+z;
      arc|=w<<(2*which);
     };
     put(a,b,i,0);
     if(x==width)continue;
     if(!need[b][a])put(b,a,i,1);
     if(i<n&&!need[i][a]&&!need[i][b])put(i,a,b,2);
    }
   }
  }
  ++done;
  auto p=row[0][2][1].f;
  int pick=max_element(p,p+3)-p;
  double gain=p[pick]-ref;
  if(!(mode&65536)&&gain<=1.e-12)return;
  vector<int>out;out.reserve(N);
  int a=0,b=1;
  auto emit=[&](int j){out.insert(out.end(),original+block[j].l,original+block[j].r);};
  for(int i=2;i<n;i++){
   int q=way[i][i-a][i-b]>>(2*pick)&3;
   if(!pick)emit(a),a=b,b=i;
   else if(pick==1)emit(b),b=i;
   else emit(i);
   pick=q;
  }
  if(pick)swap(a,b);
  emit(a);emit(b);
  if(rev)reverse(out.begin(),out.end());
  if(!validOrder(out))abort();
  State cand;cand.init(out);
  if(mode&65536){
   double exact=slope*(cand.G-s.G)-.002*(cand.E-s.E)-double(cand.cost-s.cost)*INV_B;
   if(abs(exact-gain)>1.e-7||gain< -1.e-7)abort();
   ++checks;
  }
  if(cand.cost>B||cand.F()<=BEST_F+1.e-12)return;
  ++improved;
  benefit+=100*(exp(cand.F())-exp(BEST_F))/U;
  for(int i=0;i<N;i++)changed+=s.at(i)!=cand.at(i);
  offerBest(cand);
 }
 void apply(double until,int limit){
  if(mode&8192||N<3||BEST.p.empty())return;
  double t=elapsed();
  int width=mode&1?12:mode&2?48:mode&4?8:26;
  for(int it=0;it<limit&&elapsed()<until;it++){
   int k=step++;
   int run=mode&8?1:mode&16?3:mode&32?7:1+(k/2%4)*2;
   bool rev=bool(k&1) ^ bool(mode&64);
   calls++;total+=N;
   scan(BEST,width,run,rev,until);
  }
  spent+=elapsed()-t;
 }
} stow;
