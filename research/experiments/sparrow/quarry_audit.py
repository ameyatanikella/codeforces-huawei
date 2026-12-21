"""Build a local verifier from the actual C++ assignment and sensitivity code."""
from quarry import *
def instrument():
 s=approach(dunlin())
 x=s[s.index('static vector<int>assignment('):s.index('CW static vector<int>cycleCoverPath(')]
 main=r'''
int main(){
 RNG rnd(1919203);int cases=0,finite=0,all=0;
 for(int n=2;n<=9;n++){
  N=n-1;
  for(int sample=0;sample<(n<=6?100:n==7?50:n==8?14:4);sample++){
   vector<double>w(n*n);
   for(int i=0;i<n;i++)for(int j=0;j<n;j++){
    w[n*i+j]=(int(rnd.range(2001))-1000)*.025;
    if(i==j||((j!=(i+1)%n)&&rnd.range(5)<2))w[n*i+j]=-1.e7;
   }
   auto map=assignment(w,n,-1);vector<int>take(n),trial(n);
   for(int i=1;i<=n;i++)take[map[i]-1]=i-1;
   QG_EST=1.+rnd.range(80000);quarry.mode=0;
   quarry.build(w,take,n);
   vector<double>forced(n*n,-1.e12);
   double B=0,best=-1.e12;
   for(int i=0;i<n;i++)B+=w[i*n+take[i]];
   iota(trial.begin(),trial.end(),0);
   do{
    double q=0;for(int i=0;i<n;i++)q+=w[i*n+trial[i]];
    best=max(best,q);
    for(int i=0;i<n;i++){
     double&h=forced[i*n+trial[i]];
     h=max(h,q);
    }
   }while(next_permutation(trial.begin(),trial.end()));
   assert(abs(best-B)<1.e-6);
   for(int i=0;i<n;i++){
    double keep=-1.e12;
    for(int j=0;j<n;j++)if(j!=take[i])keep=max(keep,forced[n*i+j]);
    for(int j=0;j<n;j++){
     double x=j==take[i]?keep-B:B-forced[n*i+j];
     double z=quarry.margin[i][j]*QG_EST;
     if(abs(x)>1.e6)assert(z*x>0&&abs(z)>1.e6);
     else{assert(abs(z-x)<1.e-4);++finite;}
     ++all;
    }
   }
   ++cases;
  }
 }
 printf("checked actual assignment %d cases %d decisions %d finite\n",cases,all,finite);
}
'''
 return '''#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <vector>
using namespace std;
#define HX
#define LX
static double QG_EST,elapsed(){return 0.;}
static const char*envs(const char*,const char*y){return y;}
static int N;
'''.replace('static double QG_EST,elapsed()', 'static double QG_EST;static double elapsed()')+s[s.index('struct RNG{'):s.index('static const char*envs(')]+x+main
if __name__=='__main__':
 z=instrument()
 assert 'Quarry{'in z and z.count('{')==z.count('}')
 print('audit bytes',len(z))
 if 'inspect'not in os.environ:(b/'quarry_audit.cpp').write_text(z)
