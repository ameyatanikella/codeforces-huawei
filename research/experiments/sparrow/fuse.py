from build import *
def make(code):
 s=code.replace('static void offerBest(const State&s){','''static bool guided;
static void offerBest(const State&s){
 if(guided)return;''')
 s=s.replace('static void anneal(','''static int version,lap;
static State donor,archiveX[8];
static void anneal(''')
 s=s.replace(' if(heat>.5&&N>=50)edgePrices', ''' bool warm=lap>=2;
 if(heat>.5&&N>=50)edgePrices''')
 s=s.replace(' double T0=adapt?', ''' if(lap){
  makeCandidates();flow={};memory0={};drift={};memset(dead,0,sizeof dead);
  if(warm){origin=.14;}
 }
 double T0=adapt?''')
 s=s.replace(' double invT=1.0/T0', ''' if(warm)T0*=.42;
 double invT=1.0/T0''')
 s=s.replace(' double reflect=.45;', ''' double reflect=warm?1.1:.45;
 int fog=0,bonus[505]={};double fadeAt=.04;
 // Bias the walk toward edges offered by a second trajectory. Subtract
 // a constant from every arc as well, so the packed risk stays nonnegative.
 auto guide=[&](int strength){
  if(strength==fog)return;
  for(int u=0;u<N;u++){
   int v=donor.at(donor.pos[u]+1);
   int newFee=strength;
   if(version&4){
    int k=donor.pos[u];double z=abs(k-N*.5)/N;
    if(z>.29)newFee=0;
   }
   for(int j=0;j<N;j++){
    unsigned d=unsigned(strength-fog-(j==v?newFee-bonus[u]:0));
    SR[u*N+j]+=d<<17;junction[u][j]+=d<<19;
   }
   bonus[u]=newFee;
  }
  guided=strength>0;fog=strength;
  fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
  if(!win.total)offerBest(s);
 };''')
 s=s.replace('   if(soft&&frac>=reflect', '''   if(warm&&soft&&frac>=fadeAt){
    fadeAt+=.085;
    double boost=(version&2?3.6:1.85)*min(1.,max(0.,(.51-frac)/.28));
    guide(frac>.5?0:clamp(int(5e5*boost/invT),0,520));
    if(frac<.55)for(int q=0;q<3;q++)recent.save(donor);
   }
   if(soft&&frac>=reflect''')
 s=s.replace('   if(mainPass&&shortlist&&frac>=nextMerge','   if(!guided&&mainPass&&shortlist&&frac>=nextMerge')
 s=s.replace('  if(mainPass)price=1.0+','  if(warm)price=1;else if(mainPass)price=1.0+')
 s=s.replace('    int changes=0;', '    if(warm)target*=.29;\n    int changes=0;')
 s=s.replace(' closeWindows();\n offerBest(s);',' if(guided)guide(0);\n closeWindows();\n offerBest(s);')
 s=s.replace('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);', '''   version=atoi(envs("MODE","1"));
   if(N<60||cur.cost>B)anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   else{
    double a=elapsed(),end=TL*.919;
    int runs=(version&1)?3:5;
    State original=cur,elite=cur;
    bool ori=mirrored;
    auto flip=[](State &s){reverse(s.p.begin(),s.p.end());s.rebuild(0,N-1);};
    for(lap=0;lap<runs&&elapsed()<end;lap++){
     double rel=lap<2?((runs==3?.316:.219)*(lap+1)):1.-(runs-1-lap)*(runs==3?.368:.187);
     double stop=a+(end-a)*rel;
     if(lap<2)cur=original;
     else{
      donor=elite;
      cur=archiveX[lap==2?(archiveX[0].F()<archiveX[1].F()?0:1):lap-1];
      if(lap>2||version&8){
       cur=elite;donor=archiveX[lap==2?(archiveX[0].F()<archiveX[1].F()?0:1):rng.range(lap)];
      }
     }
     BEST=cur;BEST_F=cur.F();
     net.n=0;net.next=net.start;
     anneal(cur,rng,stop,.7);
     if(mirrored!=ori){
      ori=mirrored;flip(original);flip(elite);for(int y=0;y<lap;y++)flip(archiveX[y]);
     }
     archiveX[lap]=BEST;
     if(BEST_F>elite.F())elite=BEST;
    }
    BEST=elite;BEST_F=elite.F();cur=elite;
   }''')
 return s
if __name__=='__main__':(b/'fuse.cpp').write_text(make(s))
