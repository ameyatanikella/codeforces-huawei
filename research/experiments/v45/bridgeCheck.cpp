#define USE_DRIVER
#define PACKED_FIELDS
#include "../v36/audit36.cpp"
#include "bridges.inc"
int main(){
 T_START=chrono::steady_clock::now();
 int n=0,perms=0,better=0;
 for(int trial=0;trial<240;trial++){
  auto s=generateCase(3+randomBits.range(6),trial,false);
  if(trial%2==0)B=s.cost,INV_B=1./B;
  bool vertex[256]={};
  net.n=1+randomBits.range(15);
  for(int j=0;j<=net.n;j++){
   auto p=s.p;
   if(j){
    for(int l=0;l<65;l++){
     int i=randomBits.range(N-1);
     if(!isAnc(p[i+1],p[i]))swap(p[i],p[i+1]);
    }
    copy(p.begin(),p.end(),net.p[j-1]);
   }
   int mask=0;
   for(int x:p)vertex[mask|=1<<x]=true;
  }
  double opt[6]={};auto p=s.p;
  do{
   if(!validOrder(p))continue;
   ++perms;
   int gap=0,mask=0,d=0;
   for(int x:p){
    ++d;
    if(vertex[mask|=1<<x])gap=max(gap,d),d=0;
   }
   double v=tangent(s,p);
   for(int k=gap;k<=5;k++)opt[k]=max(opt[k],v);
  }while(next_permutation(p.begin(),p.end()));
  for(int k=1;k<=5;k++){
   auto x=s;
   Bridges check;
   auto u=check.run(x,k,net.n+1);
   assert(abs(opt[k]-u)<1.e-9);
   assert(validOrder(x.p)&&fullCost(x.p)<=B&&x.F()>=s.F()-1e-10);
   n++;better+=u>opt[1]+1.e-9;
  }
 }
 printf("%d matched jump limits, %d feasible permutations, %d strictly better tangent scores than single-step.\n",n,perms,better);
}
