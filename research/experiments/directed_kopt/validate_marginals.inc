int main(){
 RNG r(988739);
 long long arcs=0,prices=0,legal=0;
 const int M=Exclusion::big;
 for(int n=2;n<=9;n++)for(int trial=0;trial<90;trial++){
  vector<double>w(n*n,-M);vector<int> p(n),rho(n),rev(n);
  iota(rho.begin(),rho.end(),0);
  for(int i=1;i<n;i++)swap(rho[i],rho[r.range(i+1)]);
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(rho[a]==b||r.range(4))
   w[a*n+b]=r.range(2)?r.range(19)-9:r.range(80000)-40000;
  exclusion.measure(w,n);
  int best=-M,forced[10][10],losing[10];
  fill_n(losing,n,-M);
  for(int i=0;i<n;i++)fill_n(forced[i],n,-M);
  iota(p.begin(),p.end(),0);
  do{
   int v=0;
   for(int i=0;i<n;i++){int a=w[n*i+p[i]];if(a==-M){v=-M;break;}v+=a;}
   if(v==-M)continue;
   best=max(best,v);
   for(int i=0;i<n;i++){
    forced[i][p[i]]=max(forced[i][p[i]],v);
    if(p[i]!=exclusion.row[i])losing[i]=max(losing[i],v);
   }
  }while(next_permutation(p.begin(),p.end()));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){
   int x=exclusion.change[i][j];
   if(j==exclusion.row[i]){
    if(losing[i]==-M?x>=-M/2:x!=losing[i]-best)abort();
   }else if(forced[i][j]==-M?x<=M/2:x!=best-forced[i][j])abort();
   ++arcs;
  }
  N=n;B=1000000000;
  O.resize(N);PIN.resize(N);lo.resize(N);hi.resize(N);ANC_W=1;ANC_BS.assign(N,0);
  for(int i=0;i<n;i++){
   O[i]=r.range(201);PIN[i]=r.range(1001);
   lo[i]=r.range(i+1);hi[i]=i+r.range(n-i);
   for(int j=0;j<i;j++)if(r.range(9)==1)ANC_BS[i]|=ANC_BS[j]|(1ULL<<j);
  }
  blockFee.prepare();
  ll charge[10][10],side[10][10];
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){
   charge[a][b]=blockFee(a,b).price;
   if(charge[a][b]<0)abort();
   ll ab=O[a]*PIN[b],ba=O[b]*PIN[a];
   side[a][b]=(hi[a]<=lo[b]||isAnc(b,a))?0:(hi[b]<=lo[a]||isAnc(a,b))?ab-ba:max(0LL,ab-ba);
   ++prices;
  }
  do{
   int mask=0;
   bool ok=true;
   for(int i=0;i<n;i++){
    int a=p[i];
    if(i<lo[a]||i>hi[a]||(ANC_BS[a]&~mask)){ok=false;break;}
    mask|=1<<a;
   }
   if(!ok)continue;
   ++legal;
   for(int i=0;i+1<n;i++){
    int a=p[i],b=p[i+1];ll price=side[a][b];
    for(int j=0;j<i;j++)price+=side[p[j]][a]+side[p[j]][b];
    for(int j=i+2;j<n;j++)price+=side[a][p[j]]+side[b][p[j]];
    if(charge[a][b]>price)abort();
    ++prices;
   }
  }while(next_permutation(p.begin(),p.end()));
 }
 printf("arcs %lld prices %lld legal %lld\n",arcs,prices,legal);
}
