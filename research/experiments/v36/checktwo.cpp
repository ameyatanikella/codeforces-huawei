#define USE_DRIVER
#define PACKED_FIELDS
#include "audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();ll comparisons=0,completions=0,both=0,best=0;
 for(int test=0;test<350;test++){
  int n=2+randomBits.range(21);State start=generateCase(n,test,test%5==1);State cur=start;
  for(int trial=0;trial<45;trial++){
   auto r=[&](int k){return randomBits.range(k);};
   int a=r(n-1),b=a+1+r(n-1-a),c=b+r(n-b),d=c+1+r(n-c);
   if(trial&1)b=a+1,d=c+1;
   WindowPenalty w;
   for(int j=0;j<N;j++)w.multiplier[j]=4+r(17);
   w.init(cur);w.total=checkPenalty(cur.p,w);assert(w.total<w.forbidden);
   double price=.62+2.*randomBits.uni(),fee=.00044*randomBits.uni();
   auto evaluate=[&](const vector<int>&p){
    if(!precedence(p))return -1.e40;
    int pen=checkPenalty(p,w);
    if(pen==w.forbidden)return -1.e40;
    ++completions;
    return tangent(cur,p)-(price-1.)*(fullCost(p)-cur.cost)*INV_B-fee*(pen-w.total);
   };
   pair0.init(cur,a,b,c,d);pair0.search(cur,w,price*INV_B,fee,0.,randomBits);
   assert(pair0.k0>=0);
   double ans=0;auto q=pair0.restore(cur,pair0.k0,pair0.k1,pair0.flip);
   vector<int>order=cur.p;
   for(int i=0;i<=pair0.m;i++)for(int j=i;j<=pair0.m;j++)for(int t=0;t<2;t++){
    auto f=pair0.restore(cur,i,j,t);
    double h=evaluate(f);
    if(h>ans)ans=h,order=f;
   }
   auto f=evaluate(q);comparisons++;
   if(abs(f-ans)>1.e-10){
    cerr<<test<<" "<<trial<<" "<<f<<" "<<ans<<endl;return 2;
   }
   best+=f>1.e-9;
   if(f>1.e-9){
    both+=q[a]!=cur.p[a]&&q[c]!=cur.p[c];
    cur.init(q);
   }
   if(trial%8==7)cur=start;
  }
 }
 cout<<"All "<<comparisons<<" joint placement searches matched brute force, "<<completions<<" evaluations including winners, "<<best<<" improvements ("<<both<<" differing on both original starts)."<<endl;
}
