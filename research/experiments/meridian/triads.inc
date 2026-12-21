// Both ends of an open join can be filled at once. The origin of an
// incoming replacement and the head of an outgoing replacement define
// the other cuts. Only keep triples with a competitive bill and final arc.
struct Triads{
 int mode=0,span=0;
 void init(int m){mode=m;span=m&1?2:m&2?6:4;}
 int give(const State&s,const WindowPenalty&w,int g,Chronicle::Trio*options,int n,double price,int depth){
  if(depth!=prevDepth&&!(mode&4))return n;
  int u=s.p[g-1],v=s.p[g],a=min(PREFN[u],span),b=min(nr[v],span);
  if(!a||!b)return n;
  double keep[10];int count=0;
  int cap=mode&8?2:6;
  auto consider=[&](int i,int j,int k){
   if(i<=0||j>=N||k<0||k>N||i==j||i==j+1||i==k||j==k)return;
   if(i<j?(k>i&&k<j):(k<j||k>i))return;
   int l=min({i,j,k}),r=max({i,j,k}),c=i+j+k-l-r;
   if(!w.freeAll&&(w.HIK[l]+r-c>8||w.LOK[c]+c-l>8))return;
   int A=s.p[i-1],B=j?s.p[j-1]:N,C=k?s.p[k-1]:N;
   int x=i<N?s.p[i]:N,y=s.p[j],z=k<N?s.p[k]:N;
   ll fee=(s.PO[r]-s.PO[c])*(s.PP[c]-s.PP[l])-(s.PP[r]-s.PP[c])*(s.PO[c]-s.PO[l]);
   if(fee*price*INV_B>scal*1.4)return;
   unsigned hi=junction[A][y]+junction[B][z]+junction[C][x];
   unsigned lo=junction[A][x]+junction[B][y]+junction[C][z];
   double q=(int(hi&524287)-int(lo&524287))*.001*s.invQG-(int(hi>>19)-int(lo>>19))*.000002-fee*price*INV_B;
   if((mode&16)&&relief.strength)q+=relief.local(A,B,C,x,y,z);
   if(count==cap&&q<=keep[0])return;
   int t=min(count,cap-1);
   if(count==cap){
    t=0;
    while(t+1<cap&&q>keep[t+1]){keep[t]=keep[t+1];options[n+t]=options[n+t+1];t++;}
   }else{
    while(t&&q<keep[t-1]){keep[t]=keep[t-1];options[n+t]=options[n+t-1];t--;}
    count++;
   }
   options[n+t]={i,j,k};keep[t]=q;
  };
  for(int x=0;x<a;x++){
   int j=s.pos[PREF[u*24+x]&65535];
   for(int y=0;y<b;y++)consider(g,j,1+s.pos[invQ[v][y]]);
   if(mode&32&&j&&j!=g){
    int z=s.p[j-1];
    for(int y=0;y<min(PREFN[z],span);y++)consider(g,j,s.pos[PREF[z*24+y]&65535]);
   }
  }
  if(mode&32)for(int x=0;x<b;x++){
   int i=1+s.pos[invQ[v][x]];if(i==N||i==g)continue;
   int z=s.p[i];for(int y=0;y<min(nr[z],span);y++)consider(i,g,1+s.pos[invQ[z][y]]);
  }
  return n+count;
 }
} triads;
