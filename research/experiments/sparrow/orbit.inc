// An alternating cycle of cut edges. Each new pair gets its own successor,
// leaving the predecessor displaced from that assignment free for the next
// exchange. The intermediate object can contain several detached subtours.
// A closure must reconstruct one complete route before it can be accepted.
struct Orbit{
 int mode=0,K,W,D;
 double scale,slope,unit,thermal;
 struct Chain{
  short cut[24];
  double raw,key;
 };
 struct Link{double value,raw,merit;int i,x;};
 int seq=0,stamp[505]={};
 int history[505][16],history0=0;
 int count[505],choice[505][24];
 float score[505][505],toll[505][505];
 long long tests=0,complete=0,path=0,feasible=0,improve=0,deep=0,hits=0,turns=0;
 void start(const State&s){
  mode=atoi(envs("MODE","0"));
  K=mode&1?16:mode&2?5:10;
  W=mode&4?4:mode&8?40:14;
  D=mode&16?5:mode&32?17:9;
  unit=.001+38*s.invQG;scale=INV_B/unit;
  refresh(s);
 }
 void refresh(const State&s){
  slope=.001*s.invQG/unit;
  for(int u=0;u<=N;u++)for(int v=0;v<=N;v++){
   unsigned e=junction[u][v];
   double h=(e&524287)*slope-(e>>19)*.000002/unit-((u==N?0:res[u])+(v==N?0:bid[v]))/unit;
   score[u][v]=h;
   if(u==N||v==N){toll[u][v]=0;continue;}
   int i=s.pos[u],j=s.pos[v];
   auto loc=[&](int z,int k){
    int at=s.pos[z];
    return clamp(((s.PO[k]-s.PO[at])*PIN[z]-(s.PP[k]-s.PP[at])*O[z])*scale,-.4,1.5)+.12*min(7,WindowPenalty::distance(z,k-(k>at)));
   };
   toll[u][v]=weight[u][v]<-1e6?1e5:(.62*min(loc(u,j),loc(v,i+1))+.16*abs(i-j)/N+.14*min(1.,tax[u][v]/unit));
  }
  for(int x=0;x<=N;x++){
   double best[24];int n=0;
   for(int y=0;y<=N;y++){
    if(x==y||toll[x][y]>1e4)continue;
    if(x==N&&lo[y]>0)continue;
    if(y==N&&hi[x]<N-1)continue;
    double key=score[x][y]-toll[x][y];
    if(n==K&&key<=best[K-1])continue;
    int i=min(n,K-1);
    while(i&&key>best[i-1]){best[i]=best[i-1];choice[x][i]=choice[x][i-1];i--;}
    best[i]=key;choice[x][i]=y;n=min(K,n+1);
   }
   count[x]=n;
  }
 }
 int tail(const State&s,int i)const{return i?s.p[i-1]:N;}
 int head(const State&s,int i)const{return i<N?s.p[i]:N;}
 double edge(const State&s,int i)const{return score[tail(s,i)][head(s,i)];}
 bool close(State&s,const Chain&z,int n,double raw,double&best,vector<int>&ans,int&size){
  complete++;
  int next[24],p[24];
  int first=0;
  for(int i=0;i<n;i++){
   int a=z.cut[i],b=first;
   if(a<z.cut[first])first=i;
   for(int j=0;j<i;j++)if(z.cut[j]<a&&(z.cut[b]>=a||z.cut[j]>z.cut[b]))b=j;
   if(i&&z.cut[b]<a){next[i]=next[b];next[b]=i;}
   else next[i]=i?([&](){int k=-1;for(int h=0;h<i;h++)if(k<0||z.cut[h]<z.cut[k])k=h;return k;})():-1;
  }
  int h=first,len=z.cut[first];
  ll po=s.PO[len],dc=0;
  for(int i=0;i<n-1;i++){
   int j=h+1==n?0:h+1;
   h=next[j];if(h<0)return false;
   int a=z.cut[j],b=z.cut[h];
   int u=s.p[a],v=s.p[b-1];
   if(len<lo[u]||len>hi[u]||len+b-a-1<lo[v]||len+b-a-1>hi[v])return false;
   p[i]=j;
   dc+=(po-s.PO[a])*(s.PP[b]-s.PP[a]);
   po+=s.PO[b]-s.PO[a];len+=b-a;
  }
  if(next[h+1==n?0:h+1]>=0)return false;
  path++;
  if((raw-dc*scale<=best||s.cost+dc>B)&&!(mode&32768))return false;
  auto candidate=s.p;
  int w=z.cut[first];
  for(int i=0;i<n-1;i++){
   int a=z.cut[p[i]],b=z.cut[next[p[i]]];
   copy_n(s.p.data()+a,b-a,candidate.data()+w);w+=b-a;
  }
  if(mode&32768){
   ll g,e;fullGEi(candidate,g,e);
   double check=(g-s.Gi)*slope-(e-s.Ei)*.000002/unit;
   if(s.cost+dc!=fullCost(candidate)||abs(raw-check)>2.e-5){fprintf(stderr,"orbit %.10g %.10g %lld %lld",raw,check,dc,fullCost(candidate)-s.cost);abort();}
  }
  if(raw-dc*scale<=best||s.cost+dc>B||!validOrder(candidate))return false;
  feasible++;
  double gain=(scoreF(candidate)-s.F())/unit;
  if(gain<=best)return false;
  size=n;best=gain;ans.swap(candidate);return true;
 }
 bool search(State&s,RNG&r,double temp){
  turns++;
  auto pick=[&](){
   int x=r.range(N+1);
   for(int i=0;i<(mode&64?0:5);i++){
    int y=r.range(N+1);
    if(edge(s,y)<edge(s,x))x=y;
   }
   return x;
  };
  Chain row[2][40],*a=row[0],*b=row[1];int cnt=1;
  int anchor=pick(),v=head(s,anchor);
  double ap=edge(s,anchor);
  a[0].cut[0]=anchor;a[0].key=a[0].raw=0;
  int size=0;double best=-temp*coins[r.next()&4095];
  vector<int>ans;
  double noise=mode&128?.15:mode&256?0.:.052;
  for(int d=1;d<D;d++){
   Link list[40*80];int m=0;
   for(int i=0;i<cnt;i++){
    Chain &z=a[i];int t=z.cut[d-1],x=tail(s,t);
    double old=edge(s,t);
    ++seq;
    for(int j=0;j<d;j++)stamp[z.cut[j]]=seq;
    auto tryAdd=[&](int k){
     if(k<0||k>N||stamp[k]==seq)return;
     stamp[k]=seq;tests++;
     int y=head(s,k),w=tail(s,k);
     double e=score[x][y],l=edge(s,k);
     double raw=z.raw+e-old;
     if(!(d&1)&&raw+score[w][v]-l>best-(mode&512?1.2:.4)){
      z.cut[d]=k;
      close(s,z,d+1,raw+score[w][v]-l,best,ans,size);
     }
     if(d+1==D||toll[x][y]>1e4||m>=40*80)return;
     double key=z.key+e-.5*(old+l)-(mode&1024?0:mode&2048?1.45:.78)*toll[x][y];
     if(mode&4096){
      int gap=abs(t-k);
      for(int h=0;h+1<d;h++)gap=min(gap,abs(z.cut[h]-k));
      key-=.022*min(gap,9);
     }
     if(key<-.9)return;
     double tt=key+noise*shock[r.next()&65535];
     if(mode&8192)tt+=.4*max(-.5,double(score[w][v]));
     list[m++]={tt,raw,key,i,k};
    };
    for(int j=0;j<count[x];j++){
     int y=choice[x][j];tryAdd(y==N?N:s.pos[y]);
    }
    if(!(d&1)){
     if(v!=N)for(int j=0;j<min(5,nr[v]);j++)tryAdd(s.pos[invQ[v][j]]+1);
     for(int j=0;j<d;j++){
      int p=z.cut[j];tryAdd(p-1);tryAdd(p+1);
      if((mode&16384)&&d<9){tryAdd(p-2);tryAdd(p+2);}
     }
    }else if(mode&65536){
     for(int j=0;j<d;j++){tryAdd(z.cut[j]-1);tryAdd(z.cut[j]+1);}
    }
    if(mode&131072)for(int j=0;j<history0;j++)tryAdd(s.pos[history[x][j]]);
   }
   if(size&&(!(mode&262144)||size>=5))break;
   if(!m)break;
   auto lt=[](const Link&a,const Link&b){return a.value>b.value;};
   if(m>W)nth_element(list,list+W,list+m,lt);
   cnt=min(m,W);
   for(int j=0;j<cnt;j++){
    auto &q=list[j];b[j]=a[q.i];b[j].cut[d]=q.x;b[j].raw=q.raw;b[j].key=q.merit;
   }
   swap(a,b);
  }
  if(!size)return false;
  s.init(ans);hits++;deep+=size>=5;improve+=best>0;offerBest(s);return true;
 }
 void run(State&s,RNG&r,double end){
  start(s);double t0=elapsed(),len=max(end-t0,1.e-9),epoch=.25;
  while(elapsed()<end){
   double z=(elapsed()-t0)/len;
   if(z>epoch){
    if(mode&131072)for(int i=0;i<N;i++)history[tail(s,i)][history0]=s.p[i];
    if(mode&131072)history0++;
    if(!(mode&1048576))s=BEST;
    refresh(s);epoch+=.25;
   }
   double temp=(mode&524288?0.:mode&2097152?.09:.037)*pow(.2,fmod(4*z,1.));
   for(int i=0;i<8;i++)search(s,r,temp);
  }
  fprintf(stderr,"rounds %lld tested %lld close %lld paths %lld feasible %lld moved %lld deep %lld improve %lld\n",turns,tests,complete,path,feasible,hits,deep,improve);
 }
};
