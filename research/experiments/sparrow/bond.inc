// Increment of the optimum unrestricted token bill when u must be
// followed immediately by v. Contract that ordered pair and merge it
// into the ratio-sorted list. Summed cross terms involving u and v
// themselves cancel in F(u+v)-F(u)-F(v), so no removal is necessary.
struct Bond{
 int mode=0;
 double contact[505][505]{},factor=0;
 ll verified=0;double total=0;
 void compute(){
  mode=atoi(envs("MODE","0"));
  if(mode&131072)return;
  factor=mode&1?.25:mode&2?1.:mode&4?2.:mode&8?4.:.57;
  if(mode&16)factor=-factor;
  int seq[505],n=0;
  ll out[506]={},price[506]={},single[505];
  for(int j=0;j<N;j++)if(O[j]||PIN[j])seq[n++]=j;
  sort(seq,seq+n,[](int a,int b){return O[a]*PIN[b]<O[b]*PIN[a];});
  for(int i=0;i<n;i++){
   int a=seq[i];
   out[i+1]=out[i]+O[a];price[i+1]=price[i]+PIN[a];
  }
  auto value=[&](ll o,ll p){
   int l=0,h=n;
   while(l<h){
    int j=(l+h)>>1,t=seq[j];
    if(O[t]*p<=o*PIN[t])l=j+1;else h=j;
   }
   return out[l]*p+(price[n]-price[l])*o;
  };
  for(int i=0;i<N;i++)single[i]=value(O[i],PIN[i]);
  for(int i=0;i<N;i++)for(int j=0;j<i;j++){
   ll sum=value(O[i]+O[j],PIN[i]+PIN[j])-single[i]-single[j];
   ll pair=O[i]*PIN[j]-O[j]*PIN[i];
   if((mode&65536)&&((i*13+j)%17==0)){
    ll slow=0;
    for(int k=0;k<N;k++)if(k!=i&&k!=j){
     slow+=min((O[i]+O[j])*PIN[k],(PIN[i]+PIN[j])*O[k])
        -min(O[i]*PIN[k],PIN[i]*O[k])-min(O[j]*PIN[k],PIN[j]*O[k]);
    }
    if(sum!=slow||sum<0)abort();
    ++verified;
   }
   for(int k=0;k<2;k++){
    int u=k?j:i,v=k?i:j;
    ll inv=max(0LL,k?-pair:pair);
    double relief=(sum+inv)*INV_B;
    total+=relief;
    contact[u][v]=factor*relief;
    if(!(mode&(64|128|256|512|1024))){
     if(mode&32)tax[u][v]=0;
     tax[u][v]+=contact[u][v];
    }
   }
  }
 }
 void show(long it,long ac){
  fprintf(stderr,"bond %d %ld %ld %lld %.8f\n",mode,it,ac,verified,total);
 }
} bond;
