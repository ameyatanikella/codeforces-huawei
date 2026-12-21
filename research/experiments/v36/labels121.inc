#include <cassert>
#include <fstream>
#include <sstream>
static int sequenceData(char**args){
 int nextAfter[2][505];
 for(int id=0;id<2;id++){
  ifstream f(args[id+2]);int a=-1;
  for(int i=0;i<N;i++){
   int z;f>>z;assert(f&&z>=1&&z<=N);--z;
   if(a>=0)nextAfter[id][a]=z;
   a=z;
  }
  nextAfter[id][a]=N;
 }
 ifstream f(args[0]),b(args[1],ios::binary);string line;
 int16_t raw[505];vector<double> fracs;vector<vector<int>> snap;
 while(getline(f,line))if(!line.compare(0,6,"EPOCH ")){
  int it;double t;string label;istringstream r(line);r>>label>>it>>t;
  b.read((char*)raw,2*N);assert(b&&r&&it==16384*(int(fracs.size())+1));
  fracs.push_back(t);snap.emplace_back(raw,raw+N);
 }
 State first;first.init(snap.front());edgePrices(first.invQG);makeCandidates();
 for(double t:{.21,.44,.63,.83}){
  int idx=upper_bound(fracs.begin(),fracs.end(),t)-fracs.begin()-1;
  assert(idx>=1&&fracs[idx]<=t);
  State s;s.init(snap[idx]);
  WindowPenalty w;fill_n(w.multiplier,N,4);w.init(s);
  recent.count=recent.slot=0;
  for(int j=idx-16*8;j<idx;j+=8)if(j>=0){
   State a;a.init(snap[j]);recent.save(a);
  }
  assert(recent.count>=1);
  for(int u=0;u<N;u++){
   BESTV[u]=-1.e9;
   for(int c:preferred[u])BESTV[u]=max(BESTV[u],sv(u,c)*s.invQG-0.002*rv(u,c)-gammaX*bid[c]);
  }
  unsigned last=0;
  for(int i=0;i<N-1;i++){
   int u=s.p[i],v=s.p[i+1];
   unsigned seen=0;
   for(int j=0;j<recent.count;j++)if(recent.next[u][j]==v)seen|=1u<<j;
   double x[Disappear::F];Disappear::attributes(s,w,i,t,seen,last,x);
   unsigned y=(nextAfter[0][u]!=v)|((nextAfter[1][u]!=v)<<1)|((nextAfter[0][u]==nextAfter[1][u])<<2);
   float row[Disappear::F+1];row[0]=y;
   for(int k=0;k<Disappear::F;k++)row[k+1]=x[k];
   assert(fwrite(row,sizeof(row),1,stdout)==1);
   last=seen;
  }
 }
 return 0;
}
