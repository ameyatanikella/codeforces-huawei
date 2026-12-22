from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s[:s.index('// A beam over arbitrary')]+s[s.index('static void polish(State&s,double deadline){'):]
s=s[:s.index('// Track connections that persist')]+s[s.index('struct Flow{'):]
s=s[:s.index('   if(mainPass&&shortlist&&frac>=.08')]+'''   if(mainPass&&shortlist&&!(iters&16383))flow.observe(s,frac);
'''+s[s.index('   if(N>=20&&(iters&16383)'):]
s=s[:s.index('   if(N>=50&&!BEST.p.empty()){')]+s[s.index('  }\n  State s=BEST.p.empty()?cur:BEST;'):]
s=s.replace('double cutoff=.82;', 'double cutoff=.975;')
s=s.replace('static void prepareIncoming(){','''static int inPool[505][24],poolN[505];
static double localWeight,localCost,localRange;
static void refreshIncoming(const State&s,int v){
 int j=s.pos[v],n=0;double rank[6];
 for(int h=0;h<poolN[v];h++){
  int u=inPool[v][h],i=s.pos[u];
  if(i+1==j)continue;
  int l=min(i+1,j),r=max(i+1,j),dir=i<j?1:-1;
  ll om=(s.PO[r]-s.PO[l])*dir,pm=(s.PP[r]-s.PP[l])*dir;
  ll cv=O[v]*pm-PIN[v]*om,cu=om*PIN[u]-pm*O[u];
  double pv=cv*INV_B+scal*.22*WindowPenalty::distance(v,i+(i<j));
  double pu=cu*INV_B+scal*.22*WindowPenalty::distance(u,j-(i<j));
  double x=weight[u][v]-alpha*res[u]-localWeight*(localCost*clamp(min(pu,pv),-scal,2*scal)+localRange*scal*(r-l)/N);
  int t=min(n,5);if(n==6&&x<=rank[5])continue;
  while(t&&x>rank[t-1])rank[t]=rank[t-1],invQ[v][t]=invQ[v][t-1],t--;
  rank[t]=x;invQ[v][t]=u;n=min(6,n+1);
 }
 nr[v]=n;
}
static void prepareIncoming(){''')
i=s.index('static void prepareIncoming()')
j=s.index('// Each recursion',i)
s=s[:i]+s[i:j].replace('12','24').replace('11','23').replace('invQ','inPool').replace('nr[v]=n;', 'poolN[v]=n;nr[v]=min(n,12);copy_n(inPool[v],nr[v],invQ[v]);')+s[j:]
s=s.replace('static int inPool','static double scal;static int inPool').replace('limitR,pruneR,scal;', 'limitR,pruneR;')
s=s.replace(' if(invK&&N>=50)prepareIncoming();',''' localWeight=atof(envs("WT","1"));localCost=atof(envs("LC",".65"));localRange=atof(envs("LR",".8"));
 if(invK&&N>=50)prepareIncoming();''')
s=s.replace('     rerank(s,u);','''     if(localWeight){refreshIncoming(s,u);refreshIncoming(s,(u+1)%N);}
     rerank(s,u);''')
s=s.replace('nextK=30;stepK=5;', 'nextK=atoi(envs("NK","30"));stepK=atoi(envs("SK","5"));')
Path('research/sources/former_names/solver_v56.cpp').write_text(s)
