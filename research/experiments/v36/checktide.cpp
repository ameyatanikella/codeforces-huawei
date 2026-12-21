#define USE_DRIVER
#define PACKED_FIELDS
#include "audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 int positions=0,nontrivial=0,steps=0;
 for(int test=0;test<172;test++){
  int n=8+randomBits.range(48);auto s=generateCase(n,test,false);
  WindowPenalty w;
  for(int i=0;i<n;i++)w.multiplier[i]=4+randomBits.range(17);
  w.init(s);w.freeAll=false;
  for(int k=0;k<n;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[n];
  for(int z=0;z<8;z++){
   bool rev=z%2;
   int l=randomBits.range(n-2),r=l+2+randomBits.range(n-1-l);
   for(int k=l;k<r;k++)beam.brk[k]=randomBits.range(3)!=1;
   beam.pen=&w;beam.prepare(s,randomBits,l,r,rev);
   for(int i=0;i<beam.units;i++){
    auto&b=beam.job[i];
    if(!(b.early<=beam.pi[i]&&beam.pi[i]<=b.late))abort();
    for(int t=0;t+b.len<=r-l;t++){
     bool open=true;int val=0;
     for(int k=b.at;k<b.to;k++){
      int p=s.p[k],slot=(rev?r-t-b.len:l+t)+k-b.at;
      int dev=w.distance(p,slot);if(dev>8)open=false;
      val+=w.multiplier[p]*dev;
     }
     if(open!=(b.early<=t&&t<=b.late))abort();
     if(open&&val!=beam.due(i,t))abort();
     nontrivial+=open&&val>0;positions++;
    }
   }
   int u=intervene(s,w,randomBits,1+.58*randomBits.uni(),.00002+randomBits.uni()*.0001,225+400*randomBits.uni(),1.e5,1.,.53);
   steps+=u;
   if(u){
    if(s.cost!=fullCost(s.p)||!precedence(s.p))abort();
    int sum=0;
    for(int k=0;k<n;k++){
     int a=s.p[k];
     if(w.distance(a,k)>8||s.pos[a]!=k)abort();
     sum+=w.multiplier[a]*w.distance(a,k);
     if(sum!=w.prefix[k+1])abort();
    }
    if(sum!=w.total)abort();
   }
  }
 }
 cout<<positions<<" soft starts checked, "<<nontrivial<<" soft-only, "<<steps<<" intervention moves."<<endl;
 if(steps<180)return 1;
}
