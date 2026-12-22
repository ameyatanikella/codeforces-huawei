#include <bits/stdc++.h>
#include <x86intrin.h>
#include <cpuid.h>
using namespace std;
int main(){
 unsigned a,b,c,d;char s[49]={};for(int i=0;i<3;i++){__get_cpuid(0x80000002+i,&a,&b,&c,&d);memcpy(s+i*16,&a,4);memcpy(s+i*16+4,&b,4);memcpy(s+i*16+8,&c,4);memcpy(s+i*16+12,&d,4);}
 printf("%s\n",s);mt19937 r(5);
 auto now=[]{return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();};
 {double t=now();unsigned long long x=1;for(long i=0;i<300000000;i++){x=x*3+1;asm volatile(""::"r"(x));}t=now()-t;printf("GHz~%.2f\n",300e6*4/t/1e9);}
 for(int kb:{16,32,128,256,512,1024,2048,4096,8192,32768}){int n=kb*16;vector<int>o(n),nx(n*16);iota(o.begin(),o.end(),0);shuffle(o.begin(),o.end(),r);
  n=kb*16;for(int i=0;i<n;i++)nx[o[i]*16]=o[(i+1)%n]*16;int p=0;for(int i=0;i<n;i++)p=nx[p];long K=6000000;double t=now();for(long i=0;i<K;i++)p=nx[p];t=now()-t;printf("%dK %.1f%c ",kb,t/K*1e9,p<0?'!':' ');}
}
