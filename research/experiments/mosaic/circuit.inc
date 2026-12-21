struct Circuits {
 static constexpr int K=9,MAX=5200,LIM=11;
 struct Segment{int a,b,left,right,low,high;double old; ll len,pin;};
 struct Edge{double value;int src;};
 struct Adj{int n,who;Edge e[LIM];};
 Adj adj[MAX];Segment seg[MAX];
 int left[505][505],right[505][505],nodes=0;
 double w[506][506],best=0,unit=0;
 int path[K+1],keep[K+1],bestN=0,touched=0,scanned=0,nEval=0;
 double timeup=0;
 State *s;
 int maxdepth,degree,maxlen;
 int bestDepth[10]={};
 double benefit[10]={};
 void init(State&x,int len){
  s=&x;nodes=0;
  for(int u=0;u<=N;u++)for(int v=0;v<=N;v++)w[u][v]=(u==N||v==N)?0:sv(u,v)*s->invQG-.002*rv(u,v);
  unit=.002+100*s->invQG;
  for(int i=0;i<=N;i++){
   int low=-N,high=N;
   for(int j=i;j<=N;j++){
    if(j>i){int z=s->p[j-1];low=max(low,lo[z]-j+1);high=min(high,hi[z]-j+1);}
    left[i][j]=low;right[i][j]=high;
    if(j-i<=len){
     int p=i?s->p[i-1]:N,q=j==N?N:s->p[j];
     double old=j>i?w[p][s->p[i]]+w[s->p[j-1]][q]:w[p][q];
     seg[nodes++]={i,j,p,q,low,high,old,s->PO[j]-s->PO[i],s->PP[j]-s->PP[i]};
    }
   }
  }
 }
 // Moving b into a's position. Estimate the cost change relative to the
 // current full order. The exact cross terms are evaluated after closure.
 inline double value(const Segment&a,const Segment&b){
  double nv=b.a==b.b?w[a.left][a.right]:w[a.left][s->p[b.a]]+w[s->p[b.b-1]][a.right];
  ll dc=(s->PO[a.a]-s->PO[b.a])*b.pin-(s->PP[a.a]-s->PP[b.a])*b.len;
  return nv-.5*(a.old+b.old)-dc*INV_B;
 }
 inline bool apart(const Segment&a,const Segment&b){return a.a>b.b||b.a>a.b;}
 void graph(){
  for(int i=0;i<nodes;i++){
   auto&a=seg[i];auto&nb=adj[i];nb.n=0;double cut=-unit*.28;
   for(int j=0;j<nodes;j++){
    auto&b=seg[j];if(!apart(a,b)||(a.a==a.b&&b.a==b.b))continue;
    int shift=a.a-b.a;
    if(shift<b.low-maxlen||shift>b.high+maxlen)continue;
    double delta=value(a,b);if(delta<=cut)continue;
    int h=min(degree-1,nb.n);
    while(h&&nb.e[h-1].value<delta){nb.e[h]=nb.e[h-1];--h;}
    nb.e[h]={delta,j};
    if(nb.n<degree)nb.n++;
    if(nb.n==degree)cut=nb.e[nb.n-1].value;
   }
  }
 }
 bool audit(int k,double est,vector<int>*output=nullptr){
  int ord[K],z=0;
  for(int a=0;a<k;a++){
   int h=a;while(h&&path[a]<path[ord[h-1]]){ord[h]=ord[h-1];h--;}
   ord[h]=a;
  }
  int last=0,dx=0;
  ll modO=0,delta=0;
  double val=0;
  if(output)output->clear();
  for(int h=0;h<k;h++){
   int i=ord[h];auto&a=seg[path[i]];auto&b=seg[path[(i+1)%k]];
   if(last>a.a||dx<left[last][a.a]||dx>right[last][a.a])return false;
   int offset=a.a+dx-b.a;
   if(offset<b.low||offset>b.high)return false;
   val+=(b.a==b.b?w[a.left][a.right]:w[a.left][s->p[b.a]]+w[s->p[b.b-1]][a.right])-a.old;
   delta+=modO*(s->PP[a.a]-s->PP[last])+(s->PO[a.a]+modO-s->PO[b.a])*b.pin;
   modO+=b.len-a.len;dx+=(b.b-b.a)-(a.b-a.a);
   if(output){
    output->insert(output->end(),s->p.begin()+last,s->p.begin()+a.a);
    output->insert(output->end(),s->p.begin()+b.a,s->p.begin()+b.b);
   }
   last=a.b;
  }
  if(output)output->insert(output->end(),s->p.begin()+last,s->p.end());
  val-=delta*INV_B;
  nEval++;
  if(output)return true;
  if(val<=best+1e-13||s->cost+delta>B)return false;
  vector<int>p;p.reserve(N);audit(k,est,&p);
  if(!validOrder(p))return false;
  if(fullCost(p)!=s->cost+delta)abort();
  double gain=scoreF(p)-s->F();
  if(gain<=best+1e-13)return false;
  best=gain;copy_n(path,k,keep);bestN=k;return true;
 }
 bool dfs(int n,double v){
  if(!(++touched&4095)&&elapsed()>timeup)return true;
  auto&nb=adj[path[n-1]];
  for(int i=0;i<nb.n;i++){
   const Edge&e=nb.e[i];
   double g=v+e.value;
   if(g<-.02*unit)break;
   int t=e.src;
   auto&a=seg[t];
   bool ok=true;
   for(int j=0;j<n-1;j++)if(!apart(a,seg[path[j]])){ok=false;break;}
   if(!ok)continue;
   path[n]=t;
   double close=g+value(a,seg[path[0]]);
   if(close>best-.022*unit){scanned++;audit(n+1,close);}
   if(n+1<maxdepth&&dfs(n+1,g))return true;
  }
  return false;
 }
 void solve(State&st,double stop){
  timeup=stop;
  maxlen=clamp(atoi(envs("SPAN","5")),1,9);
  degree=clamp(atoi(envs("FAN","6")),1,LIM);
  maxdepth=clamp(atoi(envs("DEPTH","7")),2,K);
  for(int it=0;it<12&&elapsed()<timeup;it++){
   init(st,maxlen);graph();best=0;bestN=0;
   for(int i=0;i<nodes;i++){path[0]=i;if(dfs(1,0))break;}
   if(bestN==0)break;
   vector<int>p;copy_n(keep,bestN,path);
   audit(bestN,0,&p);st.init(p);offerBest(st);bestDepth[bestN]++;benefit[bestN]+=best;
  }
 }
};
