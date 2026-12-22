"""Switch structural policies individually or in a balanced randomized trial.
Each switch is statically removable for a candidate promoted to validation."""
from surge import *
from cruise import bridgecost
factor_names='base_dispatch no_occupancy credit early_mirror history response shorter_chain biased_target measured_drift wait_merge cold_cap budget_price priority recalibrate rewards scarce'.split()
def apply(z,mode=None):
 # make switch selection constant where desired
 def enabled(k):return mode is None or (mode>>k)&1
 def sw(k):return 'sw<'+str(k)+'>()' if mode is None else 'true'
 if mode is None:
  z=one(z,'static int N;','static int N;\nstatic int setting;template<int k> inline bool sw(){return (setting>>k)&1;}')
  z=one(z,' N=(int)readInt();',' N=(int)readInt();setting=atoi(envs("MODE","0"));')
 if enabled(0):
  z=one(z,'chance=frac<.32?14:frac>.71?14:12;',f'chance={sw(0)}?(frac<.42?10:11):(frac<.32?14:frac>.71?14:12);')
  z=one(z,'  if(shortlist){\n   if((int)(rng.s>>48&15)',f'  if(shortlist&&(!{sw(0)}||int(rng.s>>60)<15)){{\n   if((int)(rng.s>>48&15)')
  z=one(z,'(soft?scal*.16*','(soft&&!'+sw(0)+'?scal*.16*')
 if enabled(1):
  z=one(z,'if(soft&&!(iters&1023)&&frac>.015',f'if(!{sw(1)}&&soft&&!(iters&1023)&&frac>.015')
  z=one(z,'memory.active=frac>=0.19','memory.active=!'+sw(1)+'&&frac>=0.19')
 if enabled(2):
  z=bridgecost(z)
  z=one(z,'branchScore=.65*clamp','branchScore='+sw(2)+'*.65*clamp')
 if enabled(3):
  z=one(z,' double reflect=.385;',' double reflect='+sw(3)+'?.23:.385;')
  z=one(z,'    reflect+=.25;','    reflect+='+sw(3)+'?.24:.25;')
 if enabled(4):
  z=one(z,'chronicle.active=mobility>.26*N*N&&M<2*N;','chronicle.active='+sw(4)+'|| (mobility>.26*N*N&&M<2*N);')
 if enabled(5):
  z=one(z,'  tc=reply.entries(s,g,options,tc);','  if(!'+sw(5)+'||depth==prevDepth)tc=reply.entries(s,g,options,tc);')
  z=one(z,'  const bool branch=depth&&!retried;','  const bool branch=depth&&!retried&&(!'+sw(5)+'||depth+1>=prevDepth);')
 if enabled(6):
  z=one(z,'  int trials=span?nextK:0;','  int trials=span?('+sw(6)+'&&depth+1<prevDepth?16:nextK):0;')
  z=one(z,'   layers=frac<.44?12:12;','   layers='+sw(6)+'&&frac<.66?7:12;')
 if enabled(7):
  # Change the target from all vertices to a mixture of all vertices
  # and those with real options in both the row and column assignments.
  z=one(z,' const unsigned shortlist=', ''' int moveable=0;
 for(int k=0;k<N;k++)moveable+=hi[k]>lo[k]+3&&PREFN[k]>4&&nr[k]>4;
 const double portion=clamp(double(moveable)/N,.50,1.);
 const unsigned shortlist=''')
  z=one(z,'    int changes=0;','    if('+sw(7)+'&&mainPass&&shortlist)target*=portion;\n    int changes=0;')
 if enabled(8):
  # Suppress drift inflation when most moves change the same tiny set.
  z=one(z,'if(frac>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);',
     'if(frac>=startLag){double h=goalTune*drift.observe(s,tau,goal,changes,target,sens);ratio*='+sw(8)+'?sqrt(h):h;}')
 if enabled(9):
  z=one(z,'double nextMerge=chronicle.active?.79:.625;', 'double nextMerge='+sw(9)+'?2.:chronicle.active?.79:.625;')
 if enabled(10):
  z=one(z,' double reflect=', ' double anchorT=0.;\n double reflect=')
  z=one(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if('''+sw(10)+'''&&soft){
    if(frac<.70){if(!anchorT)anchorT=invT;anchorT+=.004*(invT-anchorT);}
    else invT=max(invT,anchorT*(1.+.85*(frac-.70)));
   }''')
 if enabled(11):
  z=one(z,'if(mainPass)price=1.0+initprice*extra*','if(mainPass)price=1.0+initprice*extra*('+sw(11)+'?clamp(1.-4.*(B-s.cost)*INV_B,.07,1.):1.)*')
 if enabled(12):
  z=one(z,'   oldP=3+(frac<.45?-1:1)*1;','''   oldP=3+(frac<.45?-1:1)*1;
   if('''+sw(12)+'''){
    activeP=frac<.28?2:frac<.65?5:7;
    oldP=frac<.17?1:frac<.35?2:frac<.68?3:5;
   }''')
 if enabled(13):
  z=one(z,'     if(!(iters&4095))purse.sample(s);','     if(!(iters&4095)&&(!'+sw(13)+'||!(iters&16383)))purse.sample(s);')
 if enabled(14):
  z=one(z,'  strength=.855;', '  strength=.855;if('+sw(14)+')strength*=clamp((.94-frac)*2.25,.35,1.);')
 if enabled(15):
  z=one(z,'   if(soft&&frac>=adjustAt){','''   if('''+sw(15)+'''&&soft&&!(iters&16383)){
    // A rare weak link usually has few durable substitutes. Keep it
    // off the shortlist of cuts unless its utility also looks poor.
    for(int i=0;i+1<N;i++){
     int a=s.p[i],b=s.p[i+1];
     BESTV[a]=max(-1e5,BESTV[a]-.032*(.001+38*s.invQG)*(trust[a]>=12));
     if(trust[a]==0)BESTV[a]+=.12*(.001+38*s.invQG);
    }
   }
   if(soft&&frac>=adjustAt){''')
 return z
def elements(mode=None):return apply(surge(),mode)
if __name__=='__main__':build('elements',trial(elements()))
