// Construct a partial job order with gaps. A forward pass finds the
// earliest possible prefix finish and a backward pass finds the latest
// suffix start. A new item must admit an embedding between those two
// bounds and lie between all its already placed ancestors and descendants.
// The exact extra bill on all already ordered pairs is known at each gap.
struct Insertion{
 int order[505],early[506],late[506],at[505],tmp[505];
 ll o[506],p[506];
 double priority[505],saved[505];
 int n;
 double slope,price,bias;
 void rebuild(){
  early[0]=-1;late[n]=N;o[0]=p[0]=0;
  for(int i=0;i<n;i++){
   int u=order[i];at[u]=i;
   early[i+1]=max(lo[u],early[i]+1);
   o[i+1]=o[i]+O[u];p[i+1]=p[i]+PIN[u];
  }
  for(int i=n;i-->0;)late[i]=min(hi[order[i]],late[i+1]-1);
  for(int i=0;i<=n;i++)saved[i]=i&&i<n?edge(order[i-1],order[i]):0;
 }
 double edge(int u,int v){
  return sv(u,v)*slope-.002*rv(u,v);
 }
 int place(int u,int fallback,RNG&r){
  int a=0,b=n;
  while(a<n&&late[a]<=lo[u])a++;
  while(b&&early[b]>=hi[u])b--;
  for(int j=b-1;j>=a;j--)if(isAnc(u,order[j])){a=j+1;break;}
  for(int j=a;j<b;j++)if(isAnc(order[j],u)){b=j;break;}
  int arg=-1;double best=-1e15;
  for(int i=a;i<=b;i++){
   if(early[i]+1>=late[i])continue;
   int t=i?order[i-1]:-1,v=i<n?order[i]:-1;
   double bill=(o[i]*PIN[u]-p[i]*O[u])*price;
   double f=edge(t,u)+edge(u,v)-saved[i]-bill;
   if(bias)f+=bias*r.uni();
   if(f>best)best=f,arg=i;
  }
  if(arg<0)return fallback;
  return arg;
 }
 vector<int> make(RNG&r,int round){
  n=0;
  fill_n(at,N,-1);
  slope=1./QG_EST;price=INV_B*(.55+.19*(round%7));
  bias=round%4?.11*(.001+38*slope):0.;
  ll a=0,b=0;
  for(int i=0;i<N;i++)a+=O[i],b+=PIN[i];
  for(int u=0;u<N;u++){
   tmp[u]=u;
   double size=abs(O[u]*b-PIN[u]*a)*INV_B;
   double key=double(N)/(8+hi[u]-lo[u]);
   priority[u]=(.45+r.uni())*(round%3==1?key:round%3==2?1.+size*N:(.1+size*N)*sqrt(key));
  }
  sort(tmp,tmp+N,[&](int i,int j){return priority[i]>priority[j];});
  for(int k=0;k<N;k++){
   int u=tmp[k];rebuild();
   int i=place(u,-1,r);
   if(i<0){
    // An unresolved job may have no free gap. Keep its desired order,
    // then restore the full order with the deadline scheduler.
    int v=(lo[u]+hi[u])*n/(2*N);
    i=min(v,n);
   }
   for(int j=n;j>i;j--)order[j]=order[j-1];
   order[i]=u;++n;
  }
  vector<int> raw(order,order+n);
  return validOrder(raw)?raw:repairToward(raw);
 }
} insertion;
