// Mix disconnected differences between the live route and a sampled earlier
// route. Endpoints are anchors on a common increasing subsequence of positions.
// Feasibility and cost are checked after considering each proposed component.
struct Loom{
 int mode=0,step,age;
 double noise;
 int a[506],b[506],len[506],ids[506],f[506],tail[506],index[506],pre[506],sizes[506],out[506],take[506],order[506],pos[506];
 int16_t temp[506];
 int find(int u){return f[u]==u?u:f[u]=find(f[u]);}
 void init(){
  mode=atoi(envs("MODE","0"));
  step=mode&1?2048:mode&2?16384:8192;
  noise=mode&4?.41:mode&8?1.45:mode&16?.0:.95;
  age=mode&32?96:mode&64?850:380;
 }
 bool move(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  if(net.n<24)return false;
  int back=1+r.range(min(net.n,age));
  const int16_t*q=net.p[net.n-back];
  if(mode&128&&r.range(2)&&!BEST.p.empty()){
   copy_n(BEST.p.data(),N,temp);q=temp;
  }
  int m=0;
  for(int k=0;k<N;k++){
   int x=s.pos[q[k]],j;
   if(!m||tail[m-1]<x)j=m++;else j=lower_bound(tail,tail+m,x)-tail;
   tail[j]=x;index[j]=k;pre[k]=j?index[j-1]:-1;
  }
  if(N-m<2)return false;
  int j=index[m-1];
  for(int i=m;i;i--){a[i]=s.pos[q[j]];b[i]=j;j=pre[j];}
  a[0]=b[0]=-1;a[m+1]=b[m+1]=N;
  for(int i=0;i<=m;i++){
   f[i]=i;take[i]=sizes[i]=0;
   for(int k=a[i]+1;k<a[i+1];k++)ids[s.p[k]]=i;
  }
  for(int i=0;i<=m;i++)for(int k=b[i]+1;k<b[i+1];k++){
   int x=find(i),y=find(ids[q[k]]);
   if(x!=y)f[x]=y;
  }
  int nc=0;
  for(int i=0;i<=m;i++){
   int h=find(i);
   if(a[i]+1<a[i+1]){
    if(!sizes[h])order[nc++]=h;
    sizes[h]+=a[i+1]-1-a[i];
   }
  }
  if(nc<2)return false;
  for(int k=1;k<nc;k++)swap(order[k],order[r.range(k+1)]);
  int visits=mode&256?2:mode&512?12:5;
  double maxF=s.F(),local=maxF;ll dc0=s.cost;
  int prev=w.total,updates=0;
  auto keep=s.p;auto candidate=s.p;
  for(int t=0;t<nc&&visits>0;t++){
   int h=order[t];
   if((mode&1024)&&sizes[h]<3)continue;
   if(sizes[h]==N-m-1&&!(mode&2048))continue;
   take[h]=1;visits--;
   int n=0;
   for(int i=0;i<=m;i++){
    if(take[f[i]]){
     for(int k=b[i]+1;k<b[i+1];k++)candidate[n++]=q[k];
    }else for(int k=a[i]+1;k<a[i+1];k++)candidate[n++]=s.p[k];
    if(i<m)candidate[n++]=s.p[a[i+1]];
   }
   take[h]=0;
   int debt=0;
   for(int i=0;i<N;i++){
    int u=candidate[i];pos[u]=i;
    int d=WindowPenalty::distance(u,i);
    if(d>8){debt=-1;break;}
    debt+=w.multiplier[u]*d;
   }
   if(debt<0)continue;
   ll cash=fullCost(candidate);if(cash>B)continue;
   ll g,e;fullGEi(candidate,g,e);
   double value=logq(g*.001)-cash*INV_B-e*.000002;
   double gain=value-local-(price-1)*(cash-dc0)*INV_B-pressure*(debt-prev);
   if(gain+coins[r.next()&4095]*noise/invT<=1.e-12)continue;
   bool ok=true;
   for(int u=0;u<N&&ok;u++)for(int v:succ[u])if(pos[u]>=pos[v]){ok=false;break;}
   if(!ok)continue;
   keep=candidate;take[h]=1;updates++;
   local=value;prev=debt;dc0=cash;
   if(!debt&&value>BEST_F+1.e-12){State alt;alt.init(candidate);offerBest(alt);}
  }
  if(!updates)return false;
  s.init(keep);w.init(s);
  w.total=prev;w.prefix[0]=0;
  if(prev)for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  return true;
 }
} loom;
