#define USE_DRIVER
#define PACKED_FIELDS
#include "audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();int total=0,steps=0,legal=0;
 double bound=0,mean=0;
 for(int i=0;i<144;i++){
  int n=2+(i%8);
  auto s=generateCase(n,i/8,false);
  if(i%17==3)fill(O.begin(),O.end(),0LL);
  if(i%13==9)fill(PIN.begin(),PIN.end(),0LL);
  B=max(1LL,fullCost(s.p));INV_B=1./B;
  auto &v=volume;
  v.bend=1+5*randomBits.uni();v.cycles=i%10;v.setup();
  auto p=s.p;sort(p.begin(),p.end());
  do{
   ++steps;
   if(!validOrder(p))continue;
   double cost=fullCost(p)*INV_B,t=-.5,sq=0.,exact=v.offset;
   double alt=v.offset-v.loss,ub=v.charge;
   int prev=N;
   for(int i:p){
    double z=t+v.mid[i];
    if(z<v.left[i]-1e-10||z>v.right[i]+1e-10)abort();
    exact+=v.raw[i]*z-.5*v.kappa*v.x[i]*z*z;
    alt+=v.merit(i,z);
    ub-=v.deficit(prev,i);prev=i;
    sq+=v.x[i]*(z*z+v.x[i]*v.x[i]/12.);
    t+=v.x[i];
   }
   ub-=v.deficit(prev,N);++legal;
   if(abs(t-.5)>1e-10||abs(sq-1./12)>1e-10||abs(cost+exact)>1e-10||alt<exact-1e-10||ub<alt-1e-10){
    cerr<<i<<" "<<n<<" "<<cost<<" "<<exact<<" "<<alt<<" "<<ub<<" "<<sq<<endl;abort();
   }
   mean+=ub-exact;bound=max(bound,abs(cost+exact));
  }while(next_permutation(p.begin(),p.end()));
  ++total;
 }
 cerr<<total<<" instances, "<<steps<<" permutations, "<<legal<<" legal, maximum absolute error "<<bound<<", mean relaxation "<<mean/legal<<endl;
}
