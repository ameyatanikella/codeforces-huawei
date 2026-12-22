from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text()
def R(a,b,n=1):
    global s
    c=s.count(a);assert c==n,(c,a[:90]);s=s.replace(a,b)
R('static vector<vector<int>>preferred;\n','''static double ev(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
static double GC=ev("GC",1),GR=ev("GR",1),GI=ev("GI",1),GB=ev("GB",20);static int GSW=ev("GSW",6),GST=ev("GST",12),FREE=ev("FREE",1);static double GMAX=ev("GMAX",.8);
// Reduced value of each arc under the guide's posterior, in units of the objective.
static float odds[505][505];static bool guided;
static vector<vector<int>>preferred;
''')
R('return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];','return weight[a][x]-alpha*bid[x]+GC*odds[a][x]>weight[a][y]-alpha*bid[y]+GC*odds[a][y];')
R('double x=weight[u][v]-alpha*res[u];','double x=weight[u][v]-alpha*res[u]+GI*odds[u][v];')
R('-drop*(i+1==j);','-drop*(i+1==j)+GR*4.9*r*odds[u][v];')
R('swap(dead[i][j],dead[j][i]);','swap(dead[i][j],dead[j][i]);swap(odds[i][j],odds[j][i]);')
R('static bool build(State&cur,double stop){','''static void posterior(const vector<int>&p){
 double t0=elapsed();
 gd.start(1/(Qsum+88.*(N-1)));if(gd.K>GMAX*N)return;
 gd.curves(p.data());gd.setBeta(GB);gd.sweep(GSW,GST,8,.6);
 static double P[505][505];static float q[505];vector<int>A,B;
 for(int i=0;i<N;i++)fill_n(P[i],N,0.);
 for(int k=0;k+1<N;k++){
  A.clear();B.clear();for(int j=0;j<N;j++){if(lo[j]<=k&&hi[j]>=k)A.push_back(j);if(lo[j]<=k+1&&hi[j]>k)B.push_back(j);}
  const float*al=gd.al+k*gd.KS,*g=gd.g+(k+1)*gd.KS,*be=gd.be+(k+1)*gd.KS;double z=0;
  for(int b:B)q[b]=g[gd.slot[b]]*be[gd.slot[b]];
  for(int a:A){double y=0;for(int b:B)y+=gd.W[a][b]*q[b];z+=y*al[gd.slot[a]];}
  if(z>0)for(int a:A){const double x=al[gd.slot[a]]/z;for(int b:B)P[a][b]+=x*gd.W[a][b]*q[b];}
 }
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)odds[i][j]=max(-1.5,log(P[i][j]+1e-30)/gd.beta)*gd.unit;
 guided=true;if(FREE)CPU_START+=clock_t((elapsed()-t0)*CLOCKS_PER_SEC);
}
static bool build(State&cur,double stop){''')
R('   anneal(cur,rng,TL*(N<50','   if(GC+GR+GI>0&&N>=50){posterior(cur.p);if(guided)makeCandidates();}\n   anneal(cur,rng,TL*(N<50')
Path(sys.argv[2]).write_text(s)
