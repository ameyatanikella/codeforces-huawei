static int scatterMode,attempt26,gain26,ent26;
static RNG roll26(691823);
static bool scatter26(State&out,const State&b){
 // Remove five scattered runs, preserving the internal order of each.
 // Bits represent completed runs. The remaining jobs form one fixed chain.
 const int D=5,H=1<<D;
 int id[505]={},where[505]={},head[D+1],tail[D+1],seq[505],n=0;
 int len[D+1]={},early[D+1]={},late[D+1],req[505]={},need[D+1]={};
 ll tok[D+1]={},pin[D+1]={},prefix[505]={},tokens[H]={};
 int size[H]={};
 auto val=[&](int a,int z){return a<0||z<0?0.:sv(a,z)*b.invQG-.002*rv(a,z);};
 for(int t=1;t<=D;t++){
  double best=-1e20;int a=-1,h=-1;
  for(int p=0;p<14;p++){
   int i=roll26.range(N);
   if(scatterMode>=2&&t>1&&p<9){
    int u=tail[1+roll26.range(t-1)];
    if(PREFN[u])i=b.pos[PREF[24*u+roll26.range(min(5,PREFN[u]))]&65535];
   }
   int j=min(N,i+1+roll26.range(scatterMode==1?3:6));
   bool ok=true;for(int r=i;r<j;r++)ok&=!id[b.p[r]];
   if(!ok)continue;
   int x=b.at(i-1),y=b.at(j);
   double z=val(x,y)-val(x,b.p[i])-val(b.p[j-1],y);
   if(scatterMode>=2&&p<9)z+=.47*scal;
   if(z>best)a=i,h=j,best=z;
  }
  if(a<0)return false;
  head[t]=b.p[a];tail[t]=b.p[h-1];len[t]=h-a;late[t]=N;
  for(int i=a;i<h;i++){
   int u=b.p[i];id[u]=t;tok[t]+=O[u];pin[t]+=PIN[u];
   early[t]=max(early[t],lo[u]-i+a);late[t]=min(late[t],hi[u]-i+a);
  }
 }
 seq[0]=-1;
 for(int u:b.p)if(!id[u]){seq[++n]=u;where[u]=n;prefix[n]=prefix[n-1]+O[u];}
 for(int u:b.p)for(int v:pred[u]){
  if(id[v]&&id[u]!=id[v])req[u]|=1<<(id[v]-1);
  if(id[u]&&!id[v])need[id[u]]=max(need[id[u]],where[v]);
 }
 int mask[D+1]={};
 for(int u:b.p)if(id[u])mask[id[u]]|=req[u];
 for(int m=1;m<H;m++){
  int t=__builtin_ctz(m)+1;
  size[m]=size[m&(m-1)]+len[t];tokens[m]=tokens[m&(m-1)]+tok[t];
 }
 static double f[505][H][D+1];
 static unsigned char from[505][H][D+1];
 for(int i=0;i<=n;i++)for(int m=0;m<H;m++){
  int k=i+size[m];
  auto take=[&](int t,int j,int r,int u,ll p){
   double best=-1e25;int a=0;
   for(int q=0;q<=D;q++)if(f[j][r][q]>-1e20){
    double z=f[j][r][q]+val(q?tail[q]:seq[j],u);
    if(z>best)best=z,a=q;
   }
   from[i][m][t]=a;f[i][m][t]=best-(prefix[j]+tokens[r])*p*INV_B;
  };
  fill_n(f[i][m],D+1,-1e25);
  if(!k)f[i][m][0]=0;
  if(i&&!(req[seq[i]]&~m)&&lo[seq[i]]<=k-1&&hi[seq[i]]>=k-1)take(0,i-1,m,seq[i],PIN[seq[i]]);
  for(int bits=m;bits;bits&=bits-1){
   int t=__builtin_ctz(bits)+1,r=m^(1<<(t-1));
   if(!(mask[t]&~r)&&need[t]<=i&&early[t]<=k-len[t]&&late[t]>=k-len[t])take(t,i,r,head[t],pin[t]);
  }
 }
 int m=H-1,i=n,k=N;
 int t=max_element(f[n][m],f[n][m]+D+1)-f[n][m];
 if(f[n][m][t]<-1e20)return false;
 vector<int>ans(N);
 while(k){
  int q=from[i][m][t];
  if(t){k-=len[t];copy_n(b.p.begin()+b.pos[head[t]],len[t],ans.begin()+k);m^=1<<(t-1);}
  else ans[--k]=seq[i--];
  t=q;
 }
 if(ans==b.p||!validOrder(ans)||fullCost(ans)>B)return false;
 out.init(ans);return true;
}
