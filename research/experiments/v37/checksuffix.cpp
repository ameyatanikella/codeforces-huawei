#define main archived
#include "dguide37.cpp"
#undef main
#include <cassert>
static Band w;
static int checked=0,strict=0,states=0;
static bool feasible(int t,int start,int stop){return start<=t&&t<=stop;}
static double brute(int last,int time,int rem){
 int m=w.units;
 double earned=w.row[last]+w.col[m]+w.tailV[time][last];
 for(int j=0;j<m;j++)if(rem>>j&1)earned+=w.debited[j];
 double best=rem?Band::none:w.value[last][m];
 for(int j=0;j<m;j++)if(rem>>j&1){
  auto &z=w.job[j];
  if(!feasible(time,z.early,z.late)||(int(z.pred.a)&rem))continue;
  best=max(best,w.value[last][j]+brute(j,time+z.len,rem^(1<<j)));
 }
 if(best>Band::none/2){
  assert(earned+1.e-8>=best&&isfinite(earned));checked++;
  strict+=earned-1.e-8>best;
 }
 return best;
}
static void verify(){
 // Full matrix DP without shortlist truncation or a price decomposition.
 int m=w.units,N=w.pi[m];
 static double v[501][Band::M];
 for(int i=0;i<=m;i++)v[N][i]=w.priceEdge[i][m];
 for(int t=N-1;t>=0;t--)for(int i=0;i<=m;i++){
  auto &z=w.job[i];v[t][i]=Band::none;
  if(i==m?t:!feasible(t-z.len,z.early,z.late))continue;
  for(int j=0;j<m;j++){
   auto &p=w.job[j];
   if(j==i||p.len+t>N||!feasible(t,p.early,p.late))continue;
   v[t][i]=max(v[t][i],w.priceEdge[i][j]+v[t+p.len][j]);
  }
  if(v[t][i]>Band::none/2){
   assert(w.tailV[t][i]+1.e-9>=v[t][i]);states++;
   if(w.keep>=m)assert(abs(w.tailV[t][i]-v[t][i])<1.e-9);
  }
 }
 double delta=0;
 for(int i=0;i<m;i++){
  delta+=w.debited[i];
  assert(abs(w.tailV[w.pi[i+1]][i]+w.row[i]-delta-w.normal[i])<1.e-8);
 }
}
int main(){
 RNG r(3471927);
 for(int rep=0;rep<1100;rep++){
  int m=w.units=1+r.range(8);if(rep>=1094)m=w.units=126;
  int t=w.pi[0]=0;
  for(int i=0;i<m;i++){
   auto&z=w.job[i];
   z.len=m<=8?1+r.range(5):(i<122?4:3);
   z.early=t-r.range(24);z.late=t+r.range(24);
   z.pred={};
   for(int j=0;j<i;j++)if(!r.range(12))z.pred.mark(j);
   w.pi[i+1]=t+=z.len;
  }
  for(int i=0;i<=m;i++)for(int j=0;j<=m;j++)w.value[i][j]=j==(i+1)%(m+1)?0:r.uni()*4-3.;
  w.loops=r.range(6);
  double previous=1.e10;
  for(int k:{0,1,5,24}){
   w.keep=k;
   w.relax();verify();
   assert(w.tailV[0][m]<=previous+1.e-9);
   previous=w.tailV[0][m];
   if(m<=8)assert(brute(m,0,(1<<m)-1)>-1.e-9);
  }
 }
 printf("Checked %d completions (%d strict bounds) and %d suffix states.\n",checked,strict,states);
}
