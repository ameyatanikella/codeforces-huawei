#include <bits/stdc++.h>
#include <cpuid.h>
using namespace std;
int main(){
 unsigned a,b,c,d;char s[49]={};
 for(unsigned i=0;i<3;i++){__get_cpuid(0x80000002+i,&a,&b,&c,&d);memcpy(s+16*i,&a,4);memcpy(s+16*i+4,&b,4);memcpy(s+16*i+8,&c,4);memcpy(s+16*i+12,&d,4);}
 puts(s);
 for(int i=0;i<5;i++){if(!__get_cpuid_count(4,i,&a,&b,&c,&d)||!(a&31))break;printf("L%u t%u %uK w%u\n",(a>>5)&7,a&31,(((b>>22)+1)*(((b>>12)&1023)+1)*((b&4095)+1)*(c+1))>>10,(b>>22)+1);}
 __get_cpuid_count(7,0,&a,&b,&c,&d);printf("avx2 %d bmi2 %d avx512f %d ",(b>>5)&1,(b>>8)&1,(b>>16)&1);
#ifdef __AVX2__
 printf("mAVX2 ");
#endif
#ifdef __OPTIMIZE__
 printf("opt ");
#endif
 // pointer chase latencies
 for(int kb:{16,32,256,512,1024,2048,8192}){int n=kb*16;vector<int>p(n*1),o(n);iota(o.begin(),o.end(),0);mt19937 r(1);shuffle(o.begin(),o.end(),r);
  vector<int>q(n*16/16);for(int i=0;i<n;i++)q[o[i]]=o[(i+1)%n];
  vector<int>big(kb*256);int st=16;for(int i=0;i<kb*16;i++)big[i*st]=q[i]*st;
  int x=0;auto t=chrono::steady_clock::now();for(int i=0;i<3000000;i++)x=big[x];double e=chrono::duration<double>(chrono::steady_clock::now()-t).count();printf("%dK:%.1f%s ",kb,e/3e6*1e9,x==-1?"!":"");}
}
