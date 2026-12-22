"""Enumerate tilings on small synthetic jobs without using DP transitions."""
from crossbar import *
z=safe(combine(dunlin()))
z=z[:z.index('static void anneal(')]
z=z.replace('struct Crossbar{','double peakDP;\nstruct Crossbar{').replace('  if(g[N][z].sum<=1e-12)return false;', '  peakDP=g[N][z].sum;if(peakDP<=1e-12)return false;')
z+=r'''
int main(){
 T_START=chrono::steady_clock::now();
 RNG gen(2981318771);long long paths=0,legal=0,checks=0;
 crossbar.mode=4097;
 for(int p=0;p<1400;p++){
  N=4+gen.range(7);Qsum=100*N;U=Qsum+100.*(N-1);
  O.resize(N);PIN.resize(N);lo.resize(N);hi.resize(N);
  succ.assign(N,{});pred.assign(N,{});
  SR.resize(N*N);vector<int>a(N);
  iota(a.begin(),a.end(),0);
  for(int i=N;i>1;i--)swap(a[i-1],a[gen.range(i)]);
  WindowPenalty w;
  for(int k=0;k<N;k++){
   int i=a[k];
   O[i]=1+gen.range(400);PIN[i]=gen.range(500);
   lo[i]=gen.range(k+1);hi[i]=k+gen.range(N-k);
   w.multiplier[i]=4+gen.range(16);
   for(int j=0;j<N;j++){
    if(j>k&&gen.range(10)==0){succ[i].push_back(a[j]);pred[a[j]].push_back(i);}
    auto s=gen.range(100001),r=gen.range(1001);
    SR[i*N+j]=s+(r<<17);
    junction[i][j]=s+(r<<19);
    relief.rebate[i][j]=gen.range(60)*.0001;
   }
  }
  B=1000000000;INV_B=1./B;State s;s.init(a);w.init(s);
  bool hard=p%3==0;relief.strength=(p%5!=0);
  double price=.6+gen.range(10)*.2,pressure=gen.range(480)*.0000005;
  int len=2+gen.range(N-1),cap=1+gen.range(4);
  auto energy=[&](const vector<int>&h){
   ll g,e;fullGEi(h,g,e);
   double score=s.invQG*.001*g-.000002*e-price*fullCost(h)*INV_B;
   if(!hard){
    for(int i=0;i<N;i++){
     score-=pressure*w.multiplier[h[i]]*w.distance(h[i],i);
     if(i&&relief.strength)score+=relief.rebate[h[i-1]][h[i]];
    }
   }
   return score;
  };
  double ref=energy(a),mx=0;
  vector<int> tmp;
  auto dfs=[&](auto&&self,int i)->void{
   if(i==N){
    paths++;
    int pos[12];
    for(int k=0;k<N;k++){
     if(w.distance(tmp[k],k)>(hard?0:8))return;
     pos[tmp[k]]=k;
    }
    for(int u=0;u<N;u++)for(int v:succ[u])if(pos[u]>=pos[v])return;
    mx=max(mx,energy(tmp)-ref);legal++;return;
   }
   tmp.push_back(a[i]);self(self,i+1);tmp.resize(i);
   for(int j=i+2;j<=N&&j<=i+len;j++){
    for(int x=1;x<=cap&&x<j-i;x++)for(int y=1;y<=cap&&x+y<=j-i;y++){
     tmp.insert(tmp.end(),a.begin()+j-y,a.begin()+j);
     tmp.insert(tmp.end(),a.begin()+i+x,a.begin()+j-y);
     tmp.insert(tmp.end(),a.begin()+i,a.begin()+i+x);
     self(self,j);tmp.resize(i);
    }
   }
  };
  dfs(dfs,0);
  BEST_F=-1e100;peakDP=-1;
  crossbar.sweep(s,w,len,cap,1.,price,pressure,10000.,hard);
  if(fabs(peakDP-mx)>1e-8){fprintf(stderr,"mismatch %d %d %.10f %.10f\n",p,N,mx,peakDP);return 1;}
  checks++;
 }
 printf("matched %lld paths %lld legal %lld\n",checks,paths,legal);
}
'''
save('crossbar_oracle',z)
