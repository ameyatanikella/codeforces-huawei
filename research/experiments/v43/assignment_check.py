"""Run the actual price update against a long-double scalar reference."""
from front import base,root,change,here
from pathlib import Path
import sys,subprocess as sp
b=root/'bin/v43_study'
s=Path(sys.argv[1]).read_text()
i=s.index('    // A soft one-to-one assignment')
j=s.index('    rent=h_rent',i)
body=s[i:j]
f=s[:s.index('static void anneal(')]
h='''#include <cassert>
#include <random>
'''+f+'''
static void update(const State&s,int h_cycles,double h_temp,double h_lock,double h_amount,double h_alive){
'''+body+'''
}
int main(){
 mt19937 gen(6789212);
 int checked=0;
 for(int n:{2,7,23,50,103,335,500})for(int z=0;z<12;z++){
  N=n;State s;
  s.p.resize(n);iota(s.p.begin(),s.p.end(),0);shuffle(s.p.begin(),s.p.end(),gen);
  s.pos.resize(n);for(int i=0;i<n;i++)s.pos[s.p[i]]=i;
  s.invQG=1./(152*n);
  double unit=.001+38*min(.01,s.invQG);
  double temp=z%2?.045:.12,amount=z%3?.8:.42,alive=(z%3-1)*.08,lock=z%2?.05:.28;
  int rounds=1+gen()%9;
  auto draw=[&](){return unit*(double(gen()%10000)/5003-.750031);};
  static long double p[505][505];
  vector<long double>r(n),c(n),a(n),b(n,1);
  for(int i=0;i<n;i++){
   r[i]=res[i]=draw();c[i]=bid[i]=draw();
   for(int j=0;j<n;j++)weight[i][j]=i==j||z==0||gen()%4==0?-1e9:draw();
  }
  long double eps=unit*temp;
  for(int v=0;v<n;v++)for(int u=0;u<n;u++){
   long double e=weight[u][v]-(s.at(s.pos[u]+1)==v?alive*unit:0);
   long double delta=(e-r[u]-c[v])/eps;
   p[v][u]=delta< -14?0:expl(min(delta,10.L));
  }
  for(int k=0;k<rounds;k++){
   fill(a.begin(),a.end(),lock);
   for(int v=0;v<n;v++)for(int u=0;u<n;u++)a[u]+=p[v][u]*b[v];
   for(int u=0;u<n;u++)a[u]=1/a[u];
   for(int v=0;v<n;v++){
    long double d=lock;
    for(int u=0;u<n;u++)d+=p[v][u]*a[u];
    b[v]=1/d;
   }
  }
  update(s,rounds,temp,lock,amount,alive);
  for(int i=0;i<n;i++){
   assert(fabsl(res[i]-(r[i]-amount*eps*logl(a[i])))<1.e-10);
   assert(fabsl(bid[i]-(c[i]-amount*eps*logl(b[i])))<1.e-10);
   checked+=2;
  }
 }
 printf("Assignment passed %d independent endpoint price checks.\\n",checked);
}
'''
(b/'assign_test.cpp').write_text(h)
sp.run(['g++','-O1','-std=c++23','-fsanitize=address,undefined','-fno-sanitize-recover=all',b/'assign_test.cpp','-o',b/'assign_test'],check=True)
sp.run([b/'assign_test'],check=True)
