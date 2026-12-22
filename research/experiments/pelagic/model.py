from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
s=s[:s.index('static void exactBitmaskDP')]+s[s.index('static bool smallSearch'):]
s=s.replace('if(N<=15||elapsed()>=deadline)return;', 'if(elapsed()>=deadline)return;').replace('if(N<=15)exactBitmaskDP(cur,min(TL*0.30,elapsed()+0.6));\n  else exactWindowDP','exactWindowDP')
if name=='sargasso':
 i=s.index('static void alternatives(')
 j=s.index('static void makeCandidates()',i)
 s=s[:i]+'''// Project the joint adjacency weights onto near-doubly stochastic
// marginals. Null entries absorb the open ends and impossible matches.
// Dual values are in the same units as the log score.
static void alternatives(const State&s){
 static double kernel[505][505];
 double T=(.001+38*s.invQG)*.12,l[505],r[505],sum[505];
 for(int i=0;i<N;i++){
  r[i]=1;
  for(int j=0;j<N;j++){
   double x=(weight[i][j]-res[i]-bid[j])/T;
   kernel[i][j]=x< -24?0:exp(min(x,16.));
  }
 }
 for(int pass=0;pass<14;pass++){
  fill_n(sum,N,.003);
  for(int i=0;i<N;i++){
   double z=.003;
   for(int j=0;j<N;j++)z+=kernel[i][j]*r[j];
   l[i]=1/z;
   for(int j=0;j<N;j++)sum[j]+=l[i]*kernel[i][j];
  }
  for(int j=0;j<N;j++)r[j]=1/sum[j];
 }
 for(int i=0;i<N;i++){
  res[i]-=.72*T*log(l[i]);bid[i]-=.72*T*log(r[i]);
 }
}
'''+s[j:]
elif name=='nautilus':
 i=s.index('static void rerank(')
 s=s[:i]+'''// Learn the conditional payoff of each directed join over the
// current walk. Keep values in a common orientation across reversals.
static float evidence[505][505],attempts[505][505];
static inline float &statAt(float (&a)[505][505],int i,int j){
 return mirrored?a[j][i]:a[i][j];
}
'''+s[i:]
 s=s.replace('  int k=count++;\n  while(k&&key[k-1]<value)', '''  double trials=statAt(attempts,u,v);
  value+=3.6*statAt(evidence,u,v)/(trials+8.)+.38/sqrt(1.+trials);
  int k=count++;
  while(k&&key[k-1]<value)''')
 s=s.replace('   int old=win.before(m);\n   double coin=', '''   int old=win.before(m);
   if(!m.type){
    auto rateLink=[&](int i,int j){
     if(i<0||j>=N)return;
     int u=s.p[i],v=s.p[j];
     auto &n=statAt(attempts,u,v),&p=statAt(evidence,u,v);
     if(n>=32)n*=.5f,p*=.5f;
     n++;
     p+=clamp(.6+d*invT*.18,-.4,1.3);
    };
    if(!(iters&3)){
     rateLink(m.a-1,m.b);rateLink(m.c,m.a);rateLink(m.b-1,m.c+1);
    }
   }
   double coin=''')
else:raise ValueError(name)
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
