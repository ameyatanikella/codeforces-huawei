#include <bits/stdc++.h>
#include <thread>
using namespace std;
int main(){auto t0=chrono::steady_clock::now();auto wall=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
 int k=0;cin>>k;double w=0;cin>>w;vector<long long>cnt(k+1);auto burn=[&](int id){long long c=0;volatile double x=1;while(wall()<w){for(int i=0;i<2000;i++)x=x*1.0000001+1e-9;c++;}cnt[id]=c;};
 vector<thread>v;for(int i=1;i<k;i++)v.emplace_back(burn,i);burn(0);for(auto&t:v)t.join();
 cout<<"threads "<<k<<" hw "<<thread::hardware_concurrency()<<" wall "<<wall()<<" clock "<<double(clock())/CLOCKS_PER_SEC<<" work";for(int i=0;i<k;i++)cout<<" "<<cnt[i];cout<<"\n";}
