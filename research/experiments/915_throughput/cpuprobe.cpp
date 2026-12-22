#include <bits/stdc++.h>
#include <cpuid.h>
#include <x86intrin.h>
using namespace std;
static double now(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
int main(){
 unsigned a,b,c,d;char s[49]={};
 for(unsigned i=0;i<3;i++){__cpuid(0x80000002+i,a,b,c,d);memcpy(s+16*i,&a,4);memcpy(s+16*i+4,&b,4);memcpy(s+16*i+8,&c,4);memcpy(s+16*i+12,&d,4);}
 puts(s);
 __cpuid(1,a,b,c,d);printf("sse41 %u popcnt %u avx %u fma %u\n",c>>19&1,c>>23&1,c>>28&1,c>>12&1);
 __cpuid_count(7,0,a,b,c,d);printf("avx2 %u bmi1 %u bmi2 %u avx512f %u\n",b>>5&1,b>>3&1,b>>8&1,b>>16&1);
 for(unsigned leaf:{4u,0x8000001Du})for(int i=0;i<5;i++){__cpuid_count(leaf,i,a,b,c,d);if(!(a&31))break;unsigned long long z=(unsigned long long)((b>>22)+1)*((b>>12&1023)+1)*((b&4095)+1)*(c+1);printf("leaf %x L%u type %u %llu KB\n",leaf,a>>5&7,a&31,z/1024);}
 double t=now();unsigned long long r0=__rdtsc();unsigned long long x=1;for(int i=0;i<300000000;i++){asm volatile("add $1,%0":"+r"(x));}double u=now();unsigned long long r1=__rdtsc();
 printf("clock %.2f GHz tsc %.2f GHz\n",.3/(u-t),(r1-r0)/(u-t)/1e9);
 mt19937 g(1);
 for(int kb:{16,32,64,128,256,512,1024,2048,4096,8192,16384}){
  int n=kb*16;vector<int>p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),g);vector<int>m(n*16);
  for(int i=0;i<n;i++)m[p[i]*16]=p[(i+1)%n]*16;
  int q=0;for(int i=0;i<n;i++)q=m[q];
  double a=now();int k=4000000;for(int i=0;i<k;i++)q=m[q];double e=now();printf("%d KB %.2f ns%s",kb,(e-a)/k*1e9,q==-1?"!":"  ");
 }
 puts("");
}
