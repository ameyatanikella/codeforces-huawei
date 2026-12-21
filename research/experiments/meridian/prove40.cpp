#include <bits/stdc++.h>
using namespace std;
using ll=long long;
static int N;
static double tax[505][505],INV_B=1.;
vector<ll> O(505),PIN(505);
vector<vector<int>> pred(505),succ(505);
#include "contraction.inc"
int main(){
 mt19937 gen(9131117);
 int tested=0;
 for(N=2;N<=8;N++)for(int rep=0;rep<22;rep++){
  for(int i=0;i<N;i++){
   O[i]=gen()%100+1;PIN[i]=gen()%90+1;
   pred[i].clear();succ[i].clear();
   for(int j=0;j<i;j++)if(gen()%4==0)pred[i].push_back(j),succ[j].push_back(i);
  }
  for(int flip=0;flip<=1;flip++)for(int mode:{0,1,2}){
   contractCost.mode=mode;
   for(int i=0;i<N;i++)fill_n(tax[i],N,0.);
   contractCost.compute(flip,1.);
   int a[10];iota(a,a+N,0);
   double full=1e20,best[10][10];
   for(int i=0;i<N;i++)fill_n(best[i],N,1.e20);
   do{
    double bill=0,pref=0;
    for(int i=0;i<N;i++){
     int u=a[i];bill+=pref*contractCost.p[u];pref+=contractCost.o[u];
    }
    full=min(full,bill);
    for(int i=0;i+1<N;i++){
     int u=a[i],v=a[i+1];
     if(flip)swap(u,v);
     best[u][v]=min(best[u][v],bill);
    }
   }while(next_permutation(a,a+N));
   for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j){
    if(abs(best[i][j]-full-tax[i][j])>1e-6){
     cerr<<N<<' '<<rep<<' '<<mode<<' '<<flip<<' '<<i<<' '<<j<<' '<<tax[i][j]<<' '<<best[i][j]-full<<'\n';return 1;
    }
    tested++;
   }
  }
 }
 cout<<tested<<" directed pair costs agree with brute force on each relaxed instance\n";
}
