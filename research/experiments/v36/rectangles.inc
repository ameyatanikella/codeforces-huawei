// Exact feasible 4-cut exchanges and interval packing for a fixed reference.
// Two exchanged intervals never touch those of another selected exchange.
struct Rectangles{
 struct Edit{short a,b,c,d;};
 int16_t right[505][505],left[505][505];
 double cross[505][505],value[505];
 Edit source[505];
 ll visits=0,hits=0,kept=0,attempts=0,hops=0;
 int maxlen=0;
 template<class Observe>
 double optimize(const State&s, vector<int>&out,Observe observe){
  ++attempts;
  // right[b][a] is the largest endpoint of C consistent with moving A.
  // left[c][d] is the smallest start of A consistent with moving C.
  for(int k=1;k<N;k++){
   int v=N;
   for(int a=k-1;a>=0;a--){
    int u=s.p[a];v=min(v,hi[u]+k-a);
    for(int z:succ[u])if(s.pos[z]>=k)v=min(v,s.pos[z]);
    right[k][a]=v;
   }
   v=0;
   for(int d=k+1;d<=N;d++){
    int u=s.p[d-1];v=max(v,lo[u]-(d-1-k));
    for(int z:pred[u])if(s.pos[z]<k)v=max(v,s.pos[z]+1);
    left[k][d]=v;
   }
  }
  int prev[505],after[505];
  for(int k=0;k<=N;k++){
   prev[k]=k?s.p[k-1]:N;
   after[k]=k<N?s.p[k]:N;
  }
  auto reward=[&](int a,int b){
   auto x=junction[prev[a]][after[b]];
   return (x&524287)*(.001*s.invQG)-(x>>19)*.000002;
  };
  for(int j=2;j<=N;j++)for(int i=0;i+2<=j;i++)
   cross[i][j]=reward(i,j)+reward(j,i)-reward(i,i)-reward(j,j);
  fill_n(value,N+2,0.);
  fill_n(source,N+2,Edit{});
  for(int b=1;b<N;b++){
   if(value[b-1]>=value[b])value[b]=value[b-1],source[b]={};
   int low=-N,high=N;
   for(int c=b+1;c<right[b][b-1]&&c<N;++c){
    int u=s.p[c-1];
    low=max(low,lo[u]-(c-1));high=min(high,hi[u]-(c-1));
    if(left[c][c+1]>=b)continue;
    int d=N;
    for(int a=b-1;a>=0;a--){
     d=min(d,int(right[b][a]));
     while(d>c&&left[c][d]>a)--d;
     int t=c+(b-a),end=min(d,t+high),start=max(c+1,t+low);
     if(d<start)break;
     ll op=s.PO[c]-s.PO[a],pp=s.PP[c]-s.PP[a];
     for(int l=start;l<=end;l++){
      ++visits;
      ll bill=(s.PO[l]-s.PO[b])*pp-(s.PP[l]-s.PP[b])*op;
      double gain=cross[a][c]+cross[b][l]-bill*INV_B;
      observe(a,b,c,l,bill,gain);
      if(gain<=1.e-13)continue;
      hits++;
      maxlen=max(maxlen,max(b-a,l-c));
      if(gain+value[a]>value[l+1]){
       value[l+1]=gain+value[a];
       source[l+1]={(short)a,(short)b,(short)c,(short)l};
      }
     }
    }
   }
  }
  for(int k=N;k<=N+1;k++)if(value[k]<=value[k-1])value[k]=value[k-1],source[k]={};
  out=s.p;
  for(int i=N+1;i>0;){
   auto z=source[i];
   if(!z.b){--i;continue;}
   ++hops;
   auto at=out.begin()+z.a;
   at=copy(s.p.begin()+z.c,s.p.begin()+z.d,at);
   at=copy(s.p.begin()+z.b,s.p.begin()+z.c,at);
   copy(s.p.begin()+z.a,s.p.begin()+z.b,at);
   i=z.a;
  }
  return value[N+1];
 }
 bool solve(State&s){
  vector<int> sol;
  double delta=optimize(s,sol,[](int,int,int,int,ll,double){});
  if(delta>1.e-12&&validOrder(sol)&&fullCost(sol)<=B&&scoreF(sol)>s.F()+1.e-12){
   s.init(sol);offerBest(s);kept++;return true;
  }
  return false;
 }
};
