#include <bits/stdc++.h>
#include <x86intrin.h>
using namespace std;
extern "C" __declspec(dllimport) int __stdcall GetProcessTimes(void*,void*,void*,void*,void*);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long*);
extern "C" __declspec(dllimport) int __stdcall QueryThreadCycleTime(void*,unsigned long long*);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread();
extern "C" __declspec(dllimport) unsigned __stdcall GetTickCount();
int main(){
 int z;scanf("%d",&z);unsigned long long a,b,c,d,s=0;long long q;const int R=20000;
 auto run=[&](const char*n,auto f){vector<unsigned>t(R);unsigned long long t0=__rdtsc();for(int i=0;i<R;i++){unsigned long long x=__rdtsc();f();t[i]=unsigned(__rdtsc()-x);}unsigned long long t1=__rdtsc();sort(t.begin(),t.end());printf("%s mean %.0f median %u p90 %u | ",n,double(t1-t0)/R,t[R/2],t[R*9/10]);};
 run("GetProcessTimes",[&]{GetProcessTimes(GetCurrentProcess(),&a,&b,&c,&d);s+=c+d;});
 run("clock",[&]{s+=clock();});
 run("QPC",[&]{QueryPerformanceCounter(&q);s+=q;});
 run("ThreadCycles",[&]{QueryThreadCycleTime(GetCurrentThread(),&a);s+=a;});
 run("steady",[&]{s+=chrono::steady_clock::now().time_since_epoch().count();});
 run("tick",[&]{s+=GetTickCount();});
 run("rdtsc",[&]{s+=__rdtsc();});
 // step of the process clock
 GetProcessTimes(GetCurrentProcess(),&a,&b,&c,&d);unsigned long long p=c+d,u0=__rdtsc();int n=0;unsigned long long g=0;for(int i=0;i<3000000&&n<20;i++){GetProcessTimes(GetCurrentProcess(),&a,&b,&c,&d);if(c+d!=p){g+=c+d-p;p=c+d;n++;}}
 printf("clock step %.3f ms over %d steps, %.2f GHz tsc %llu",g*1e-4/max(1,n),n,(__rdtsc()-u0)/(g*100.+1),s&1);
}
