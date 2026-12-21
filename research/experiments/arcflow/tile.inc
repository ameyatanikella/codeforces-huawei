struct Tiling{
 static constexpr int K=5;
 struct Line {double value; int left,prev,n,order[K+1];};
 struct Perm {int a[K],inv[K];};
 Line dp[505][505];
 vector<Perm> perm[K+1];
 int left[505][505],right[505][505],firstAfter[505][505];
 double link[505][505];
 double join[505];int source[505],edge[505];
 double unit;long long checked=0;
 Tiling(){
  for(int n=1;n<=K;n++){
   Perm p;iota(p.a,p.a+n,0);
   do{
    int mx=-1;bool ok=true;
    for(int k=0;k<n;k++){
     p.inv[p.a[k]]=k;mx=max(mx,p.a[k]);
     if(k<n-1&&(mx==k||p.a[k+1]==p.a[k]+1))ok=false;
    }
    if(ok)perm[n].push_back(p);
   }while(next_permutation(p.a,p.a+n));
  }
 }
 int maxLen[6]={0,1,145,56,22,10};
 int run(State&s,double stop,int pieces=4){
  unit=.001+38*s.invQG;
  for(int a=0;a<N;a++){
   int llow=-N,high=N;
   for(int b=a;b<N;b++){
    int u=s.p[b];llow=max(llow,lo[u]-b);high=min(high,hi[u]-b);
    left[a][b+1]=llow;right[a][b+1]=high;
   }
   fill_n(firstAfter[a],N,N);
   for(int v:succ[s.p[a]])firstAfter[a][s.pos[v]]=s.pos[v];
   for(int b=N-2;b>=0;--b)firstAfter[a][b]=min(firstAfter[a][b],firstAfter[a][b+1]);
  }
  for(int a=0;a<=N;a++){
   for(int b=0;b<N;b++){
    dp[a][b].value=-1e10;
    link[a][b]=a==N?0.:sv(s.p[a],s.p[b])*s.invQG-.002*rv(s.p[a],s.p[b]);
   }
  }
  dp[0][N].value=0;
  int ref[506];double val[506]={};ref[0]=N;
  for(int j=1;j<=N;j++){ref[j]=j-1;val[j]=link[ref[j-1]][j-1];}
  int last=0,end=0;double best=1e-13;
  int maxSpan=*max_element(maxLen+1,maxLen+pieces+1);
  for(int st=0;st<N&&elapsed()<stop;st++){
   int hi=min(st+maxSpan,N);
   for(int a=st;a<hi;a++){
    double z=-1e20;
    for(int v=st?max(0,st-maxSpan):N;v<(st?st:N+1);v++){
     double candidate=dp[st][v].value+link[v][a]-val[st+1];
     if(candidate>z)z=candidate,source[a]=v;
    }
    join[a]=z;
   }
   if(join[st]>best)best=join[st],end=st,last=source[st];
   // Once an indecomposable piece closes, it can affect the
   // next one only through the identity of the exposed endpoint.
   int cut[K+1];cut[0]=st;
   for(int n=1;n<=pieces;n++){
    int hi=min(N,st+maxLen[n]);
    auto fill=[&](auto&&self,int i,double removed)->void{
     if(i<=n){
      for(int j=cut[i-1]+1;j<=hi-n+i;j++){
       cut[i]=j;
       self(self,i+1,removed+(i<n?val[j+1]:0.));
      }
      return;
     }
     int to=cut[n];
     for(const Perm &p:perm[n]){
      int head=cut[p.a[0]],tail=cut[p.a[n-1]+1]-1;
      auto &target=dp[to][tail];
      double gain=join[head]-removed;
      int at=st;ll tok=s.PO[at],money=0;bool valid=true;
      for(int k=0;k<n;k++){
       int h=p.a[k],a=cut[h],b=cut[h+1];
       if(at-a<left[a][b]||at-a>right[a][b]){valid=false;break;}
       if(k)gain+=link[cut[p.a[k-1]+1]-1][a];
       money+=(tok-s.PO[a])*(s.PP[b]-s.PP[a]);
       at+=b-a;tok+=s.PO[b]-s.PO[a];
      }
      if(!valid)continue;
      checked++;
      gain-=money*INV_B;
      if(gain<=target.value)continue;
      for(int k=0;k<n&&valid;k++)for(int j=k+1;j<n&&valid;j++)if(p.inv[k]>p.inv[j])
       for(int x=cut[k];x<cut[k+1];x++)if(firstAfter[x][cut[j]]<cut[j+1]){valid=false;break;}
      if(!valid)continue;
      target.value=gain;target.left=st;target.prev=source[head];target.n=n;
      for(int k=0;k<n;k++)target.order[k]=cut[p.a[k]]*512+cut[p.a[k]+1];
      if(to==N&&gain>best)best=gain,end=N,last=tail;
     }
    };
    fill(fill,1,0.);
   }
  }
  if(end==0)return 0;
  auto q=s.p;int swaps=0;
  while(end){
   Line&t=dp[end][last];int j=t.left;
   for(int k=0;k<t.n;k++){
    int a=t.order[k]/512,b=t.order[k]%512;
    for(int i=a;i<b;i++)q[j++]=s.p[i];
   }
   swaps+=t.n>1;end=t.left;last=t.prev;
  }
  if(!validOrder(q))abort();
  if(fullCost(q)<=B&&scoreF(q)>s.F()+1e-13){s.init(q);offerBest(s);return swaps;}
  return 0;
 }
};
