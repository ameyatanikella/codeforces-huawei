// Local measurement only. Fixed work with data-dependent branches,
// dependent loads and scalar floating point in roughly the annealer's mix.
#include <chrono>
#include <cmath>
#include <thread>
#include <cstdio>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <ctime>
using namespace std;
using moment=chrono::steady_clock;
static unsigned data_[1<<16];
static volatile double checksum;
__attribute__((noinline)) static double sample(unsigned x){
 double s=.25,a=.948,b=.349;
 unsigned j=x&65535;
 for(int i=0;i<175000;i++){
  x=(x^(x<<13));x=(x^(x>>17));x=(x^(x<<5));
  unsigned t=data_[(j+x)&65535];j=(x+t)&65535;
  if((x&31)<13){
   double w=(t&524287)*1.e-5+b*a;
   if(w>b)a=.99*a+.01*w;else b=.90*b+.10*w;
   s+=w*a;
  }else b=.965*b+.0000002*(t&65535);
 }
 return s;
}
int main(int argc,char**argv){
 unsigned y=87;for(auto&t:data_)t=(y=y*1664525u+1013904223u);
 int reps=atoi(argv[1]);checksum=sample(123);
 for(int rep=0;rep<reps;rep++){
  auto start=moment::now();clock_t c0=clock();
  checksum=sample(1234+rep%8);
  double cpu=(clock()-c0)*1000./CLOCKS_PER_SEC;
  double wall=chrono::duration<double,milli>(moment::now()-start).count();
  double t=chrono::duration<double>(chrono::system_clock::now().time_since_epoch()).count();
  printf("%.4f %.4f %.4f\n",t,cpu,wall);fflush(stdout);
  if(argc<3)this_thread::sleep_for(chrono::milliseconds(240));
 }
}
