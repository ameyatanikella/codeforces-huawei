// Reference calculation based on full history with explicit weights.
#define USE_DRIVER
#include "../v36/audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 int comparisons=0;
 for(int z=0;z<40;z++){
  State s=generateCase(25+randomBits.range(40),z,z%2);
  Response47 controller;
  vector<long double> X,Y,W;
  long double share=0;
  for(int t=1;t<=600;t++){
   int k=randomBits.range(N-1);
   swap(s.p[k],s.p[k+1]);s.init(vector<int>(s.p));
   double f=t/600.,inv=2500+3*t,price=1.4-.4*f;
   int penalty=randomBits.range(11);
   double q=1.e-6;
   if(z%3==1)s.cost+=randomBits.range(3000000)*1000000LL;
   if(z%3==2)s.cost=123456789;
   X.push_back(s.cost*INV_B);Y.push_back(s.F()-penalty*q);
   long double step=1.L/min(t,96);
   for(auto &a:W)a*=1-step;
   W.push_back(step);
   if(t>=96&&t%32==0){
    long double u=0,v=0,c=0,r=0;
    for(int i=0;i<t;i++)u+=W[i]*X[i],v+=W[i]*Y[i];
    for(int i=0;i<t;i++)c+=W[i]*(X[i]-u)*(Y[i]-v),r+=W[i]*(X[i]-u)*(X[i]-u);
    share=.76L*share+.24L*clamp(-c/(r+1.L/(inv*inv)),-1.L,1.L);
   }
   double scale=clamp(min(8.*(f-.1),8.*(.93-f)),0.,1.);
   double expected=price*(1+.35*scale*share);
   double actual=controller.update(s,price,q,penalty,f,inv);
   assert(abs(actual-expected)<1e-10);comparisons++;
  }
 }
 printf("Explicit history matched %d adaptive token prices.\n",comparisons);
}
