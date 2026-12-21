// Independently expand every candidate exclusion for three synchronous rounds.
// Test the compact two-value representation against explicit directed messages.
#define USE_DRIVER
#include "../v36/audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 int cases=0,comparisons=0;
 for(int test=0;test<360;test++){
  State a=generateCase(4+randomBits.range(23),test,test%7==0);
  double sc=.001+38*min(.01,a.invQG);
  for(int x=0;x<N;x++)rerank(a,x);
  market46.run(a,sc);
  using Grid=vector<vector<double>>;
  Grid left(N,vector<double>(N)),right=left,score=left;
  for(int x=0;x<N;x++)for(int y=0;y<N;y++){
   left[x][y]=res[x];right[x][y]=bid[y];
   score[x][y]=-1.e10;
  }
  for(int x=0;x<N;x++)for(int k=0;k<min(PREFN[x],10);k++){
   int y=PREF[24*x+k]&65535,i=a.pos[x],j=a.pos[y];
   double d=abs(j-i-1);
   int near=min(max({0,lo[x]-j+1,j-1-hi[x]}),max({0,lo[y]-i-1,i+1-hi[y]}));
   score[x][y]=sv(x,y)*a.invQG-rv(x,y)*.002-market46.toll*sc*min(3.,.021*d+.17*near);
  }
  for(int t=0;t<market46.iters;t++){
   Grid L=left,R=right;
   for(int x=0;x<N;x++)for(int y=0;y<N;y++){
    L[x][y]=res[x]-.4*sc; R[x][y]=bid[y]-.4*sc;
    for(int other=0;other<N;other++){
     if(other!=y)L[x][y]=max(L[x][y],score[x][other]-right[x][other]);
     if(other!=x)R[x][y]=max(R[x][y],score[other][y]-left[other][y]);
    }
   }
   left.swap(L);right.swap(R);
  }
  for(int x=0;x<N;x++)for(int y=0;y<N;y++){
   assert(abs(left[x][y]-market46.row[x].leave(y))<1e-11);
   assert(abs(right[x][y]-market46.col[y].leave(x))<1e-11);
   comparisons+=2;
  }
  cases++;
 }
 printf("Explicit exclusions matched %d messages in %d instances.\n",comparisons,cases);
}
