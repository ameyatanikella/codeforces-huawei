// Preserve two subsequences of disjoint agents, optionally using a donor for
// one strand. In each row, the next ordinal of either strand determines the
// whole prefix set and its exact price. Use a tangent only for the log gain.
HX
struct Strands{
 static constexpr int L=505;
 struct Piece{int v,need;ll o;};
 struct Cell{double f[2];unsigned char pick[2];};
 Cell layer[L][L];
 Piece a[L],b[L];
 int side[L],rank[L],list[L],m=0;
 long long builds=0,valid=0,changed=0;int peak=0;
 bool solve(State&s,const vector<int>&d,double price,bool check){
  int n=0,m=0;a[0]=b[0]={-1,0,0};
  for(int i=0;i<N;i++){
   int u=s.p[i],v=d[i];
   if(!side[u]){a[n+1]={u,0,a[n].o+O[u]};rank[u]=++n;}
   if(side[v]){b[m+1]={v,0,b[m].o+O[v]};rank[v]=++m;}
  }
  if(!m||!n)return false;
  ++builds;
  for(int i=0;i<N;i++){
   auto&x=side[i]?b[rank[i]]:a[rank[i]];
   for(int y:pred[i])if(side[i]!=side[y])x.need=max(x.need,rank[y]);
  }
  double slope=s.invQG*.001;
  auto f=[&](int u,int v){auto p=sr(u,v);return (p&131071)*slope-(p>>17)*.000002;};
  double neg=-1e40;
  layer[0][0].f[0]=layer[0][0].f[1]=0;
  for(int i=0;i<=n;i++)for(int j=!i;j<=m;j++){
   Cell&z=layer[i][j];int k=i+j-1;
   auto step=[&](const Cell&before,int p,int q,const Piece&x,int t,int who){
    if(t<x.need||lo[x.v]>k||hi[x.v]<k)return;
    if(max(before.f[0],before.f[1])<neg/2)return;
    double r=before.f[0]+f(a[p].v,x.v),l=before.f[1]+f(b[q].v,x.v);
    z.f[who]=max(r,l)-(a[p].o+b[q].o)*PIN[x.v]*INV_B*price;
    z.pick[who]=l>r;
   };
   z.f[0]=z.f[1]=neg;
   if(i)step(layer[i-1][j],i-1,j,a[i],j,0);
   if(j)step(layer[i][j-1],i,j-1,b[j],i,1);
  }
  auto&x=layer[n][m];double top=max(x.f[0],x.f[1]);
  if(top<neg*.5)return false;
  ++valid;
  double bound=s.G*s.invQG-s.E*.002-(s.cost-anchorCost)*INV_B*price;
  if(!check&&top<=bound+1e-12)return false;
  int prev=x.f[1]>x.f[0];vector<int>out(N);
  for(int k=N-1;k>=0;k--){
   int next=layer[n][m].pick[prev];out[k]=prev?b[m--].v:a[n--].v;prev=next;
  }
  State y;y.init(out);if(y.p!=s.p)++changed;
  if(check&&(!validOrder(out)||abs(top-(y.G*s.invQG-y.E*.002-(y.cost-anchorCost)*INV_B*price))>1e-8))abort();
  if(y.cost>B||y.F()<=s.F()+1e-12)return false;
  int dif=0;
  for(int i=0;i<N;i++)dif+=s.at(s.pos[y.p[i]]+1)!=y.at(i+1);
  peak=max(peak,dif);
  s=std::move(y);return true;
 }
 bool choose(State&s,const State&t,RNG&r,int method,bool check){
  fill_n(side,N,0);int x=r.range(N);int m=0;
  if(method==0){
   for(int v:s.p)side[v]=r.range(2);
  }else if(method<4){
   int span=min(N,method==1?2+r.range(10):method==2?7+r.range(35):20+r.range(max(1,N-20)));
   x=r.range(N-span+1);
   for(int i=x;i<x+span;i++)side[t.p[i]]=1;
  }else if(method==4||method==5){
   int len=0;
   for(int i=0;i<N;i++)if(s.at(s.pos[t.p[i]]+1)!=t.at(i+1))list[len++]=i;
   if(!len)return false;
   int y=1+r.range(min(len,method==4?5:42));
   for(int i=0;i<y;i++){
    int u=list[r.range(len)];
    if(u+1<N)side[t.p[u]]=side[t.p[u+1]]=1;
   }
  }else if(method==6||method==7){
   int mate[L];
   for(int i=0;i<=N;i++){
    int a=i?s.pos[t.p[i-1]]+1:0,b=i==N?N:s.pos[t.p[i]];
    mate[a]=b;if(a!=b)list[m++]=a;
   }
   if(!m)return false;
   int h=list[r.range(m)],u=h,cap=method==6?N+1:2+r.range(15);
   do{if(u)side[s.p[u-1]]=1;if(u<N)side[s.p[u]]=1;u=mate[u];}while(u!=h&&--cap);
  }else if(method==8){
   int e=0;
   for(int i=0;i<N;i++){
    if(i==0||s.at(s.pos[t.p[i]]-1)!=t.p[i-1])e=r.range(2);
    side[t.p[i]]=e;
   }
  }else{
   int size=r.range(24)+1;
   for(int k=0;k<size;k++)side[s.p[r.range(N)]]=1;
  }
  return solve(s,method?t.p:s.p,1.,check);
 }
};
