// State [i][j] covers exactly the original prefix of length i and ends in p[j-1].
// Each label already pays for the internal arcs, but not the outgoing boundary.
// Edges to labels in later layers keep one job, rotate two blocks, or exchange two
// blocks across a fixed middle. Touching exchanges share one scored boundary.
static bool stitch(State&s,double stop,int K,double price,const vector<double>&e){
 static double dp[505][505],row[505];
 static short need[505][505];
 struct Back{short i,j,c;};
 static Back back[505][505];
 int p[505],jbest[505],left[505],right[505],prior[505];
 for(int i=0;i<N;++i){
  int x=s.p[i];
  p[i]=x;left[i]=i-lo[x];right[i]=hi[x]-i;
  int m=-1;
  for(int a=i;a>=max(0,i-K+1);--a){
   for(int y:pred[s.p[a]])if(s.pos[y]<a)m=max(m,s.pos[y]);
   // Need the largest external predecessor at start a (internal ones must drop).
   if(m>=a){
    m=-1;
    for(int q=a;q<=i;++q)for(int y:pred[s.p[q]])if(s.pos[y]<a)m=max(m,s.pos[y]);
   }
   need[a][i+1]=m;
  }
  fill_n(dp[i+1],i+2,-1e50);
  prior[i]=i?s.p[i-1]:N;
 }
 prior[N]=s.p[N-1];
 int n=N+1;
 const int span=atoi(envs("SPAN","500"));
 auto arc=[&](int j,int k){return e[prior[j]*n+p[k]];};
 p[N]=N;
 double f[505]={};
 for(int i=0;i<N;++i)f[i+1]=f[i]+arc(i,i);
 dp[0][0]=0;
 int mark[505]={};
 double cost=price*INV_B;
 for(int a=0;a<N;++a){
  if((a&7)==0&&elapsed()>stop)return false;
  int hit=N,can=N;
  int upto=min(N-1,a+span);
  for(int k=a;k<=upto;k++)row[k]=-1e49;
  // Merge proposals with the same prefix and next job.
  for(int j=a;j>=0;--j)if(dp[a][j]>-1e30){
   double v=dp[a][j];
   for(int k=a;k<=upto;++k){
    double x=v+arc(j,k);
    if(x>row[k])row[k]=x,jbest[k]=j;
   }
  }
  dp[a+1][a+1]=row[a];back[a+1][a+1]={(short)a,(short)jbest[a],-1};
  for(int b=a+1;b<=upto;++b){
   int l=b-a;
   can=min(can,right[b-1]);if(!can)break;
   if(hit<b){
    hit=b;while(hit<N&&mark[hit]!=a+1)++hit;
   }
   for(int v:succ[p[b-1]]){
    int q=s.pos[v];mark[q]=a+1;if(q>=b)hit=min(hit,q);
   }
   int z=min(hit,b+can);
   double v=row[b]+f[b]-f[a+1];
   ll o=s.PO[b]-s.PO[a],w=s.PP[b]-s.PP[a];
   for(int d=b+1;d<=z;++d){
    if(left[d-1]<l)break;
    ll dc=(s.PO[d]-s.PO[b])*w-(s.PP[d]-s.PP[b])*o;
    double t=v+f[d]-f[b+1]+arc(d,a)-cost*dc;
    if(t>dp[d][b])dp[d][b]=t,back[d][b]={(short)a,(short)jbest[b],(short)b};
   }
   if(l>K)continue;
   int down=N,up=N;
   for(int c=b+1;c<z&&c<=upto;++c){
    down=min(down,left[c-1]);up=min(up,right[c-1]);
    int mn=max(1,l-down),mx=min({K,l+up,z-c});
    if(mn>mx||left[c]<c-a||need[c][c+1]>=a)continue;
    double g=row[c]+f[b]-f[a+1]+f[c]-f[b+1]+arc(c,a)-f[c+1];
    ll o1=s.PO[c]-s.PO[a],p1=s.PP[c]-s.PP[a];
    for(int d=c+1;d<=c+mx;++d){
     if(left[d-1]<c-a)break;
     if(d<c+mn)continue;
     if(need[c][d]>=a)break;
     ll dc=(s.PO[d]-s.PO[b])*p1-(s.PP[d]-s.PP[b])*o1;
     double t=g+f[d]+arc(d,b)-cost*dc;
     if(t>dp[d][b])dp[d][b]=t,back[d][b]={(short)a,(short)jbest[c],(short)c};
    }
   }
  }
 }
 int j=max_element(dp[N],dp[N]+n)-dp[N];if(dp[N][j]<f[N]+1e-12)return false;
 vector<int>r=s.p;
 for(int d=N;d;){
  auto [a,x,c]=back[d][j];
  if(c>=0){
   auto t=copy(p+c,p+d,r.begin()+a);
   t=copy(p+j,p+c,t);copy(p+a,p+j,t);
  }
  j=x;d=a;
 }
 if(!validOrder(r)){fprintf(stderr,"INVALID");return false;}
 if(fullCost(r)>B)return false;
 s.init(r);offerBest(s);return true;
}
static void stitchSearch(RNG&rng,double stop){
 if(BEST.p.empty())return;
 const int K=atoi(envs("K","4")),n=N+1;
 State s=BEST;
 vector<double>e(n*n),orig(n*n);
 double initial=BEST_F;
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)orig[i*n+j]=sv(i,j)*s.invQG-.002*rv(i,j);
 e=orig;
 int cnt=0,moves=0;
 double pressure=(.001+38*s.invQG)*atof(envs("PRESS",".39"));
 for(;elapsed()<stop;++cnt){
  bool ok=stitch(s,stop,(cnt%4==1)?0:K,1.0,e);
  moves+=ok;
  if(cnt==0&&getenv("LOG"))fprintf(stderr," first %.6g",BEST_F-initial);
  if(cnt%19==18)e=orig,s=BEST;
  else if(!ok||cnt%3==2){
   for(int k=1;k<N;++k)if(!rng.range(21))e[s.p[k-1]*n+s.p[k]]-=pressure*(.6+.8*rng.uni());
  }
 }
 if(getenv("LOG"))fprintf(stderr," total %.6g %d/%d",BEST_F-initial,moves,cnt);
}
