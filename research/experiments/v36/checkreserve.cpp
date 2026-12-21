#define USE_DRIVER
#define PACKED_FIELDS
#include "audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();ll solves=0,tries=0,wins=0,far=0;
 static Reserve f;
 for(int test=0;test<210;test++){
  int n=4+randomBits.range(21);auto s=generateCase(n,test,test%3==1);
  auto r=[&](int k){return randomBits.range(k);};
  for(int trial=0;trial<10;trial++){
   int a=r(n),len=min({n-2,n-a,1+r(6)});
   double price=.5+randomBits.uni()*1.8;
   f.setup(s,a,a+len,price);
   for(int t=0;t<87;t++){
    int i=r(f.m-1),j=i+1+r(f.m-i-1),k=j+1+r(f.m-j);
    if(t%3==0)j=i+1;
    auto z=f.evaluate(i,j,k);
    double high=-1.e20;int arg=-1;solves++;
    for(int g=0;g<=f.m;g++){
     tries++;auto p=f.form(s,i,j,k,g);
     if(!validOrder(p))continue;
     double q=tangent(s,p)-(price-1.)*(fullCost(p)-s.cost)*INV_B;
     if(q>high)high=q,arg=g;
    }
    if((z.at<0)!=(arg<0)||(arg>=0&&abs(z.val-high)>1.e-10)){
     cerr<<"Mismatch "<<n<<" "<<a<<" "<<len<<" "<<i<<" "<<j<<" "<<k<<" "<<arg<<" "<<z.at<<" "<<high<<" "<<z.val<<endl;
     return 1;
    }
    if(z.at>=0){
     auto p=f.form(s,i,j,k,z.at);assert(validOrder(p));
     double q=tangent(s,p)-(price-1.)*(fullCost(p)-s.cost)*INV_B;
     if(abs(q-high)>1.e-10)return 2;
     if(q>1.e-10){wins++;far+=abs(z.at-a)>6;}
    }
   }
  }
 }
 cout<<solves<<" conditional searches match enumeration, "<<tries<<" placements, "<<wins<<" improving under the tangent, "<<far<<" over six slots from the old index."<<endl;
}
