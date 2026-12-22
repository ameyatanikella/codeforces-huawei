// Two legal precedence orders define a narrow family of alternative
// prefixes. At each position allow either parent set, or postpone one
// exclusive job while taking one from the other parent early. Equal
// sets from different parents use a single table. The last job remains
// part of the label because its next link is still open.
struct Ribbon{
 int plan=0;
 static constexpr int W=6,M=W*W*2+2,L=W+4,H=256;
 struct Edge{short job,via;};
 Edge trail[505][M*L];
 struct Mark{double val;int job;};
 struct Cell{uint64_t key;int n;Mark z[L];};
 struct Layer{
  Cell rows[M];int n,id[H];
  void clear(){n=0;fill_n(id,H,-1);}
  int& entry(uint64_t key){
   int i=key>>(64-8);
   while(id[i]>=0&&rows[id[i]].key!=key)i=(i+1)&(H-1);
   return id[i];
  }
 } tab[2];
 uint64_t tag[505];
 Ribbon(){RNG r(9579137);for(auto& a:tag)a=r.next();}
 long calls=0,nodes=0,audit=0,novel=0,won=0,records=0,changed=0;
 double duration=0;
 bool fuse(State&s,WindowPenalty&w,const int*other,double price,double pressure){
  ++calls;
  const int *p[2]={s.p.data(),other};
  int at[2][505],first[2][505],last[2][505];
  for(int j=0;j<2;j++){
   for(int i=0;i<N;i++)at[j][p[j][i]]=i;
   for(int u=0;u<N;u++){
    int a=-1,b=N;
    for(int v:pred[u])a=max(a,at[j][v]);
    for(int v:succ[u])b=min(b,at[j][v]);
    first[j][u]=a;last[j][u]=b;
   }
  }
  ll load[2]={};uint64_t h[2]={};
  auto*u=tab,*v=tab+1;
  u->clear();u->entry(0)=u->n++;u->rows[0].key=0;u->rows[0].n=1;u->rows[0].z[0]={0,N};
  double slope=.001*s.invQG,bill=price*INV_B;
  auto edge=[&](int a,int b){
   if(a==N)return 0.;
   unsigned e=junction[a][b];
   return (e&524287)*slope-(e>>19)*.000002;
  };
  const int cap=plan&32?3:plan&512?1:W;
  for(int k=0;k<N;k++){
   v->clear();
   int gap[2][W],num[2]={};
   for(int j=0;j<2;j++){
    int t=p[j][k];
    load[j]+=O[t];h[j]^=tag[t];
    for(int l=k;l>=0&&num[j]<cap;l--){
     int a=p[j][l];
     if(at[1-j][a]>k)gap[j][num[j]++]=a;
    }
   }
   for(int j=0;j<2;j++){
    int t=p[j][k];
    auto make=[&](int a,int b){
     uint64_t key=h[j];ll sum=load[j];
     if(a>=0){key^=tag[a]^tag[b];sum+=O[b]-O[a];}
     int& idx=v->entry(key);if(idx>=0)return;
     idx=v->n++;
     Cell&dst=v->rows[idx];dst.key=key;dst.n=0;
     auto emit=[&](int x){
      int id=u->entry(key^tag[x]);if(id<0)return;
      int d=w.distance(x,k);if(d>8)return;
      Cell&src=u->rows[id];
      int via=-1;double top=-1e30;
      for(int l=0;l<src.n;l++){
       double q=src.z[l].val+edge(src.z[l].job,x);
       if(q>top)top=q,via=l;
      }
      if(via<0)return;
      top-=bill*double((sum-O[x])*PIN[x])+pressure*(w.multiplier[x]*d);
      int off=dst.n++;
      dst.z[off]={top,x};
      trail[k][idx*L+off]={(short)x,(short)(id*L+via)};
      ++nodes;
     };
     if(t!=a)emit(t);
     if(b>=0)emit(b);
     if(t==a||a<0||num[j]<=3){
      for(int y=0;y<num[j];y++){
       int x=gap[j][y];if(x!=a&&x!=t)emit(x);
      }
      int x=p[1-j][k];
      if(at[j][x]<k)emit(x);
     }
    };
    make(-1,-1);
    for(int m=0;m<num[j];m++){
     int a=gap[j][m];if(last[j][a]<=k)continue;
     for(int r=0;r<num[1-j];r++){
      int b=gap[1-j][r];if(first[j][b]>k)continue;
      make(a,b);
     }
    }
   }
   swap(u,v);
  }
  auto&end=u->rows[0];if(!end.n)return false;
  int ix=0;
  for(int x=1;x<end.n;x++)if(end.z[x].val>end.z[ix].val)ix=x;
  double target=end.z[ix].val;
  vector<int>out(N);int pay=0,different=0;
  for(int k=N-1;k>=0;k--){
   Edge e=trail[k][ix];out[k]=e.job;ix=e.via;
   pay+=w.distance(e.job,k)*w.multiplier[e.job];
   different+=out[k]!=s.p[k];
  }
  State q;q.init(out);
  if(plan&65536){
   ++audit;
   double actual=0,base=0;
   for(int i=0;i<N;i++){
    int x=out[i];
    if(q.pos[x]!=i||w.distance(x,i)>8)abort();
    for(int t:pred[x])if(q.pos[t]>=i)abort();
    actual+=edge(i?out[i-1]:N,x)-bill*double(q.PO[i]*PIN[x]);
    base+=edge(i?s.p[i-1]:N,s.p[i])-bill*double(s.PO[i]*PIN[s.p[i]]);
   }
   if(abs(actual-pay*pressure-target)>1.e-7||target+1.e-8<base-pressure*w.total)abort();
   if(different&&!equal(out.begin(),out.end(),other))++novel;
  }
  if(!different||q.cost>B)return false;
  for(int i=0;i<N;i++){
   int x=out[i];if(q.pos[x]!=i)return false;
   for(int t:pred[x])if(q.pos[t]>=i)return false;
  }
  double prior=BEST_F;if(!pay)offerBest(q);records+=BEST_F>prior+1.e-12;
  if(q.F()-s.F()-(q.cost-s.cost)*(price-1.)*INV_B<=pressure*(pay-w.total)+1.e-13)return false;
  ++won;changed+=different;
  s=q;w.init(s);w.total=pay;
  if(pay)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  tide.record(s);
  return true;
 }
