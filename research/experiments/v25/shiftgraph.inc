// Move a succession of disjoint blocks, leaving a hole where the first
// block stood. The chain may close at the start or end in any empty gap.
static int glen,rounds,grace;
static int passesG,nG;static double savedG;
static bool transfer(State&s,int len,double deadline){
 struct Hole{int i,j,l,r;double cut;};
 struct Path{int n=0,id[10];double z=0;};
 const int n=N+1;
 static float edge[505][505];
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)edge[i][j]=(i==N||j==N)?0:sv(i,j)*s.invQG-.002*rv(i,j);
 vector<Hole> v;v.reserve(n*(len+1));
 for(int l=0;l<=len;l++)for(int i=0;i+l<=N;i++){
  int a=i?s.p[i-1]:N,b=i+l<N?s.p[i+l]:N;
  v.push_back({i,i+l,a,b,edge[a][b]});
 }
 int m=v.size();
 vector<Path> d(m);
 vector<int> active(m),next;
 iota(active.begin(),active.end(),0);
 vector<int> loA(m),hiA(m);
 for(int t=n;t<m;t++){
  auto &y=v[t];
  d[t].id[0]=t;d[t].n=1;
  int a=0,b=N;
  for(int i=y.i;i<y.j;i++){
   int u=s.p[i];a=max(a,lo[u]-i+y.i);b=min(b,hi[u]-i+y.i);
   for(int p:pred[u])if(s.pos[p]<y.i)a=max(a,s.pos[p]+1);
   for(int p:succ[u])if(s.pos[p]>=y.j)b=min(b,s.pos[p]);
  }
  loA[t]=a-grace;hiA[t]=b+grace+y.j-y.i;
 }
 Path best;double value=s.F();vector<int> order;int nh=0;
 auto evaluate=[&](Path p,int target){
  int dest[505],after[505];fill_n(dest,n,-1);
  for(int j=0;j<p.n;j++){
   int x=j+1<p.n?p.id[j+1]:target;
   dest[v[x].i]=p.id[j];after[v[x].i]=v[x].j;
  }
  const Hole &start=v[p.id[0]];
  if(target<n){dest[start.i]=0;after[start.i]=start.j;}
  vector<int> tmp;tmp.reserve(N);
  for(int i=0;i<n;){
   if(dest[i]>=0){
    auto h=v[dest[i]];
    tmp.insert(tmp.end(),s.p.begin()+h.i,s.p.begin()+h.j);
    if(after[i]>i){i=after[i];continue;}
   }
   if(i<N)tmp.push_back(s.p[i]);++i;
  }
  if(int(tmp.size())!=N||!validOrder(tmp)||fullCost(tmp)>B)return;
  double f=scoreF(tmp);
  if(f>value+1e-11){value=f;best=p;best.z=f-s.F();order=move(tmp);}
 };
 for(int pass=0;pass<rounds;pass++){
  next.clear();
  for(int t:active){
   if(t<n)continue;
   if(!(nh++&15)&&elapsed()>=deadline)break;
   Path path=d[t];if(path.n>rounds)continue;
   auto &y=v[t];int u=s.p[y.i],w=s.p[y.j-1];
   double po=(s.PO[y.j]-s.PO[y.i])*INV_B,pp=(s.PP[y.j]-s.PP[y.i])*INV_B;
   double base=path.z+y.cut-edge[y.l][u]-edge[w][y.r]+pp*s.PO[y.i]-po*s.PP[y.i];
   auto test=[&](int j){
    auto &x=v[j];
    if(x.i<loA[t]||x.i>hiA[t]||(x.i<=y.j&&y.i<=x.j))return;
    double gain=base+edge[x.l][u]+edge[w][x.r]-x.cut+po*s.PP[x.i]-pp*s.PO[x.i];
    bool stop=j<n||j==path.id[0];
    if(gain<=(stop?best.z*.94+1e-10:d[j].z+1e-10))return;
    for(int h=int(j==path.id[0]);h<path.n-1;h++){
     auto &q=v[path.id[h]];if(q.i<=x.j&&x.i<=q.j)return;
    }
    if(stop)evaluate(path,j);
    else if(path.n<rounds){
     if(d[j].n<=pass+1)next.push_back(j);
     d[j]=path;d[j].id[d[j].n++]=j;d[j].z=gain;
    }
   };
   if(path.n>1)for(int j=0;j<n;j++)test(j);
   if(path.n==rounds){if(path.n>=3)test(path.id[0]);continue;}
   for(int j=n;j<m;j++)test(j);
  }
  if(elapsed()>=deadline||next.empty())break;
  sort(next.begin(),next.end());next.erase(unique(next.begin(),next.end()),next.end());
  active.swap(next);
 }
 passesG++;
 if(order.empty())return false;
 nG++;savedG+=best.z;considerRoute(s,order);return true;
}
