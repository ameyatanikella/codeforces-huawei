from fourth_bundle import *
import re
preamble=r'''#include<bits/stdc++.h>
#pragma GCC optimize("O1")
#define HX _Pragma("GCC optimize(\"O3\")")
#define LX _Pragma("GCC optimize(\"O1\")")
#define CW __attribute__((__optimize__("O1"),__noinline__))
using namespace std;
using ll=long long;
using CK=chrono::steady_clock;
CK::time_point T_START;
clock_t CPU_START;
bool CPU_BUDGET;
#ifdef _WIN32
extern "C" __declspec(dllimport)int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);
#endif
static double elapsed(){
 double w=chrono::duration<double>(CK::now()-T_START).count();
 if(!CPU_BUDGET)return w;
#ifdef _WIN32
 static double t=-1,p=0,u=0;
 if(w-t>.005){
  uint64_t a=0,b=0,c=0,d=0;
  p=GetProcessTimes((void*)(intptr_t)-1,&a,&b,&c,&d)?(c+d)*1e-7:w;
  t=w;
 }
 u=max(u,p+(w-t));
 return max(u,.5*w);
#else
 return max(double(clock()-CPU_START)/CLOCKS_PER_SEC,w*(4.75/4.82));
#endif
}
'''
def shorten(z):
 z=preamble+z[z.index('struct RNG{'):]
 return z.replace('chrono::steady_clock::now()','CK::now()')
if __name__=='__main__':print(len(preamble),preamble[:205])
