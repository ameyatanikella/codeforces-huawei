static int mode26,tries26,gains26,jumps26;
static RNG rand26(146231);
static void mix26(int16_t*p,const State&b,int mode){
 // A prefix of either topological order is closed under prerequisites.
 int rank[505],idx[505],a=0,j=0;
 int16_t q[505];
 for(int i=0;i<N;i++)rank[p[i]]=i,idx[i]=b.pos[i];
 if(mode==5){
  // Ordering by a convex combination preserves every precedence.
  int w=1+rand26.range(4);
  sort(p,p+N,[&](int x,int y){return w*(rank[x]-rank[y])+(5-w)*(idx[x]-idx[y])<0;});
  return;
 }
 bool done[505]={};
 int shift=rand26.range(41)-20;
 for(int k=0;k<N;k++){
  while(done[p[a]])a++;
  while(done[b.p[j]])j++;
  int v=a<j+shift?p[a]:b.p[j];
  q[k]=v;done[v]=true;
 }
 copy_n(q,N,p);
}
static bool splice26(State&out,const State&b,const int16_t*donor){
 // Preserve two internally ordered streams and optimize their interleaving.
 int label[505],pos[505],need[505]={},x[505],y[505],m=0,n=0;
 int cut=rand26.range(N),width=10+rand26.range(max(1,N/4));
 for(int i=0;i<N;i++)label[b.p[i]]=(i+N-cut)%N<width;
 for(int i=0;i<N;i++){
  int u=b.p[i],v=donor[i];
  if(!label[u])x[++m]=u,pos[u]=m;
  if(label[v])y[++n]=v,pos[v]=n;
 }
 for(int u=0;u<N;u++)for(int v:pred[u])if(label[u]!=label[v])need[u]=max(need[u],pos[v]);
 x[0]=y[0]=N;
 ll sx[505]={},sy[505]={};
 for(int i=1;i<=m;i++)sx[i]=sx[i-1]+O[x[i]];
 for(int j=1;j<=n;j++)sy[j]=sy[j-1]+O[y[j]];
 static double f[505][505][2];
 static unsigned char prev[505][505][2];
 auto e=[&](int a,int z){return a==N?0.:sv(a,z)*b.invQG-.002*rv(a,z);};
 f[0][0][0]=f[0][0][1]=0;
 for(int i=0;i<=m;i++)for(int j=0;j<=n;j++){
  int k=i+j-1;if(k<0)continue;
  for(int t=0;t<2;t++){
   double &v=f[i][j][t];v=-1e25;
   int a=i-(t==0),d=j-t,z=t?y[j]:x[i];
   if(a<0||d<0||lo[z]>k||hi[z]<k||need[z]>(t?i:j))continue;
   double h=f[a][d][0]+e(x[a],z),r=f[a][d][1]+e(y[d],z);
   prev[i][j][t]=h<r;
   v=max(h,r)-(sx[a]+sy[d])*PIN[z]*INV_B;
  }
 }
 int t=f[m][n][1]>f[m][n][0];
 if(f[m][n][t]<-1e20)return false;
 vector<int>q(N);
 for(int k=N;k--;){
  int r=prev[m][n][t];q[k]=t?y[n--]:x[m--];t=r;
 }
 if(!validOrder(q)||fullCost(q)>B||q==b.p)return false;
 out.init(q);return true;
}
static void relink26(const State&b,const int16_t*d){
 // Pull maximal common runs to the donor prefix. Score all feasible waypoints.
 vector<int>q=b.p;
 double best=BEST_F;vector<int>ans;
 for(int k=0;k<N;){
  int i=k;while(q[i]!=d[k])i++;
  int n=1;while(i+n<N&&q[i+n]==d[k+n])n++;
  if(i!=k){
   rotate(q.begin()+k,q.begin()+i,q.begin()+i+n);
   if(validOrder(q)&&fullCost(q)<=B){
    double v=scoreF(q);if(v>best)best=v,ans=q;
   }
  }
  k+=n;
 }
 if(!ans.empty()){State c;c.init(ans);offerBest(c);}
}
