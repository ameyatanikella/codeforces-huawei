#define USE_DRIVER
#define PACKED_FIELDS
#include "audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 ll cases=0,enumerated=0,accepted=0,soft=0;
 double worst=0;net.n=1;
 for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);
 for(int i=0;i<420;i++){
  int n=2+randomBits.range(7);State s=generateCase(n,i,false);
  WindowPenalty w;for(int i=0;i<n;i++)w.multiplier[i]=1+randomBits.range(15);
  w.init(s);
  for(int k=0;k<n;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[n];
  auto permutation=[&](){
   auto p=s.p;
   for(int k=0;k<10*n;k++){
    int j=randomBits.range(n-1);swap(p[j],p[j+1]);
    if(!precedence(p))swap(p[j],p[j+1]);
   }
   return p;
  };
  for(int z=0;z<4;z++){
   auto p=s.p,q=permutation();int l=i%2?0:randomBits.range(n-1),r=i%2?n:l+2+randomBits.range(n-1-l);
   bool rev=z&1;
   auto right=q;int j=l;
   for(int v:q)if(l<=v&&v<r)right[j++]=v;
   auto left=p;
   joint.w=&w;joint.coins0=&randomBits;
   double rate=1+randomBits.uni()*2;
   joint.tariff=rate*INV_B;joint.temp=z<2?0:.01+.1*randomBits.uni();
   joint.fee=.00015*randomBits.uni();
   double value=joint.solve(s,l,r,left.data()+l,right.data()+l,rev);
   ++cases;
   if(rev)reverse(left.begin()+l,left.begin()+r),reverse(right.begin()+l,right.begin()+r);
   bool seen=false;long double high=-1e20,mass=0;
   do{
    if(!precedence(p))continue;
    bool used[9]={},ok=true;
    int a=l,b=l,pen=0;
    for(int j=l;j<r;j++){
     int x=p[rev?r-1-j+l:j];
     while(a<r&&used[left[a]])a++;
     while(b<r&&used[right[b]])b++;
     if(x!=left[a]&&x!=right[b]){ok=false;break;}
     used[x]=1;int d=WindowPenalty::distance(p[j],j);
     if(d>8){ok=false;break;}
     pen+=d*w.multiplier[p[j]];
    }
    if(!ok)continue;
    enumerated++;soft+=pen!=0;
    long double f=-pen*joint.fee;
    ll cum=0;
    for(int j=l;j<r;j++){
     int x=p[j];f-=cum*PIN[x]*joint.tariff;cum+=O[x];
    }
    for(int j=max(1,l);j<=min(n-1,r);j++){
     int u=p[j-1],v=p[j];
     f+=sv(u,v)*s.invQG-.002*rv(u,v);
    }
    high=max(high,f);if(joint.temp)mass+=exp(f/joint.temp);
    seen|=joint.solution==p;
   }while(next_permutation(p.begin()+l,p.begin()+r));
   if(!seen)abort();
   double dif=abs(double(value-(joint.temp?log(mass)*joint.temp:high)));worst=max(worst,dif);
   if(dif>1.e-8)abort();
  }
  for(int h=0;h<8;h++){
   auto q=permutation();copy_n(q.data(),n,net.p[0]);
   accepted+=joint.intervene(s,w,randomBits,1.2,.0001,15.,.6,1.,1.e6);
   if(!precedence(s.p)||fullCost(s.p)!=s.cost)abort();
  }
 }
 cout<<"Joint thermal check "<<cases<<" complete distributions, "<<enumerated<<" in domain, "<<soft<<" with penalties, "<<accepted<<" accepted, worst error "<<worst<<endl;
}
