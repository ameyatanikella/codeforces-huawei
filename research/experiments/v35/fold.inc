// Coarsen a stretch into jobs with internally frozen orders. A macro
// move shifts two runs of jobs and prices their exact cross product.
// External arcs never change direction because membership is fixed.
static int fold(State&s,WindowPenalty&w,RNG&rng,int L,int R,int m,int steps,double heat,double mu,double pressure,double deadline){
 using Bits=uint64_t;
 int id[505],a[66],q[66],best[64],pos[65],n[64];
 ll o[64],p[64],po[65]={},pp[65]={};
 Bits incoming[64]={},outgoing[64]={},mask[65]={};
 double link[66][66];
 pair<double,int>cuts[505];
 double scale=.001+38*min(.01,s.invQG);
 auto W=[&](int i,int j){return s.invQG*sv(i,j)-.002*rv(i,j);};
 double amp=scale*(.15+1.3*rng.uni());
 for(int k=L+1;k<R;k++){
  int x=s.p[k-1],y=s.p[k];
  cuts[k-L-1]={W(x,y)-.72*(res[x]+bid[y])+amp*rng.uni(),k};
 }
 if(m<R-L)nth_element(cuts,cuts+m-1,cuts+R-L-1);
 a[0]=L;a[m]=R;
 for(int i=1;i<m;i++)a[i]=cuts[i-1].second;
 sort(a+1,a+m);
 int base[64],limit[64];
 pos[0]=L;
 for(int i=0;i<m;i++){
  base[i]=N;limit[i]=-1;
  for(int k=a[i];k<a[i+1];k++){
   int u=s.p[k];id[u]=i;
   base[i]=min(base[i],hi[u]-k);
   limit[i]=max(limit[i],lo[u]-k);
   for(int v:pred[u])if(s.pos[v]>=L&&s.pos[v]<a[i]){
    incoming[i]|=1ULL<<id[v];outgoing[id[v]]|=1ULL<<i;
   }
  }
  n[i]=a[i+1]-a[i];pos[i+1]=a[i+1];
  o[i]=s.PO[a[i+1]]-s.PO[a[i]];p[i]=s.PP[a[i+1]]-s.PP[a[i]];
  po[i+1]=po[i]+o[i];pp[i+1]=pp[i]+p[i];q[i+1]=i;mask[i+1]=mask[i]^(1ULL<<i);
 }
 q[0]=m;q[m+1]=m;
 for(int i=0;i<=m;i++)for(int j=0;j<=m;j++)
  link[i][j]=W(s.at(i==m?L-1:a[i+1]-1),s.at(j==m?R:a[j]));
 auto fee=[&](int j,int d){
  if(d>=limit[j]&&d<=base[j])return 0;
  if(d<limit[j]-8||d>base[j]+8)return 100000;
  int h=0;
  for(int k=a[j];k<a[j+1];k++)h+=w.weight[k]*WindowPenalty::distance(s.p[k],k+d);
  return h;
 };
 int f[64],cnt=0;
 for(int i=0;i<m;i++)f[i]=fee(i,0);
 double high=0,val=0,T=0;
 ll bill=s.cost;
 for(int it=0;it<steps;it++){
  if(!(it&255)){
   if(elapsed()>=deadline)break;
   T=heat*exp(-2.85*it/steps);
  }
  Bits r=rng.next();
  int x=int((uint64_t(uint32_t(r))*m)>>32),z=int(((r>>32)*m)>>32);
  if(x==z)continue;
  if(x>z)swap(x,z);
  ++z;
  int len=1+min(z-x-2,__builtin_ctz((unsigned(r>>8)&15)|16u));
  int y=r&1?x+len:z-len;
  int h=q[x],i=q[y],j=q[z],u=q[x+1],v=q[y+1],g=q[z+1];
  double change=link[h][v]+link[j][u]+link[i][g]-link[h][u]-link[i][v]-link[j][g];
  ll dc=(po[z]-po[y])*(pp[y]-pp[x])-(pp[z]-pp[y])*(po[y]-po[x]);
  change-=dc*mu*INV_B;
  double credit=change+T*coins[r>>34&4095];
  if(credit+pressure*cnt<=0||bill+dc>B)continue;
  Bits cross=0;
  if(y-x<z-y){
   for(int k=x;k<y;k++)cross|=outgoing[q[k+1]];
   if(cross&(mask[z]^mask[y]))continue;
  }else{
   for(int k=y;k<z;k++)cross|=incoming[q[k+1]];
   if(cross&(mask[x]^mask[y]))continue;
  }
  int diff=0;
  for(int k=x;k<z;k++){
   int b=q[k+1];diff+=fee(b,pos[k]-a[b]+(k<y?pos[z]-pos[y]:pos[x]-pos[y]))-f[b];
   if(diff>50000)break;
  }
  if(diff>50000||credit<=pressure*diff)continue;
  rotate(q+1+x,q+1+y,q+1+z);
  for(int k=x;k<z;k++){
   int b=q[k+1];po[k+1]=po[k]+o[b];pp[k+1]=pp[k]+p[b];
   mask[k+1]=mask[k]^(1ULL<<b);f[b]=fee(b,pos[k]-a[b]);pos[k+1]=pos[k]+n[b];
  }
  bill+=dc;val+=change-pressure*diff;cnt+=diff;
  if(val>high+1e-12){high=val;memcpy(best,q+1,m*sizeof(int));}
 }
 if(!high)return 0;
 State t=s;int k=L;
 for(int j=0;j<m;j++)for(int r=a[best[j]];r<a[best[j]+1];r++)t.p[k++]=s.p[r];
 t.init(t.p);
 Move h;h.a=L;h.c=R-1;
 int diff=-w.before(h);
 for(int j=L;j<R;j++)diff+=w.multiplier[t.p[j]]*WindowPenalty::distance(t.p[j],j);
 if(t.F()-s.F()-(mu-1)*(t.cost-s.cost)*INV_B<pressure*diff)return 0;
 s=std::move(t);w.update(s,h,diff);
 if(!w.total)offerBest(s);
 return 1;
}
