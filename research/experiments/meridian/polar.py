"""Balanced 16-row orthogonal screens centered on the 913--914 lineage.
Randomize the column assignments and signs independently by *local* case.
Each structural option is tested both in and out with all other options
balanced. With replication, aliasing of interactions has expectation zero.
"""
from release3 import *
labels='learn credit allowance persistence eligibility archive relieve threshold endpoint adaptive mirror fan cohere precheck budget'.split()
def polar(z,mask=None):
 # Indicators 0..14, assigned only by the external training harness.
 t='''static int treatments;
static inline bool choose(int k){return (treatments>>k)&1;}
''' if mask is None else '''static constexpr bool choose(int k){return (MASK>>k)&1;}
'''.replace('MASK',str(mask))
 z=replace(z,'static int N;', t+'static int N;')
 if mask is None:z=replace(z,' propagateWindows();',' treatments=atoi(envs("TRIAL","0"));\n propagateWindows();')
 # 0 value of the learnt root ranking, 1 depth ranking. They need not
 # prefer the same changes to the distribution of active endpoints.
 z=replace(z,'   key+=.33*(merit-.95-key);','   if(choose(0))key+=.62*(merit-.95-key);')
 z=replace(z,'     earned+=1.*(pred+.078*scal-earned);','     if(choose(1))earned=pred+.041*scal;')
 # 2 cap on spending, 3 store only until the move has lost relevance.
 z=replace(z,'limitR=.34;','limitR=choose(2)?.395:.22;')
 z=replace(z,'tide.at-cell.when<4800&&room<=cell.room+.024*scal','tide.at-cell.when<(choose(3)?16000:1460)&&room<=cell.room+(choose(3)?.042:.009)*scal')
 # 4 allow roots past the eligibility screen in proportion to their
 # observed rate of complete repairs and their total cost in expansions.
 z=replace(z,'struct Filter{','''struct Filter{
 double succRate=.23,effort=1.;
 int branches=0;
 void feedback(bool ok){
  succRate+=.002*(ok-succRate);effort+=.002*(min(8,branches)-effort);
 }
''')
 z=replace(z,'  boundary=clamp(boundary+.0022*(accept-(.72*(.45+frac))*paid),','  double share=choose(4)?clamp(.57+1.81*succRate-.064*effort,.31,1.25):1.;\n  boundary=clamp(boundary+.0022*(accept-(.72*(.45+frac))*share*paid),')
 z=replace(z,'static bool retried;', 'static int pathsChecked;\nstatic bool retried;')
 z=replace(z,' if(depth==prevDepth)retried=false;', ' if(depth==prevDepth)retried=false,pathsChecked=0;')
 z=replace(z,' turn(s,w,m,v);room-=v*pressure;', ' ++pathsChecked;turn(s,w,m,v);room-=v*pressure;')
 z=replace(z,'     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     bool ok=chainStep(s,win,m,d+coin,price,pressure,prevDepth);
     filter0.branches=pathsChecked;filter0.feedback(ok);
     if(ok){''')
 # 5 use old arcs across a broader family, 6 adapt the strength,
 # 7 use another quantile as the lower bound for the temporary discount.
 z=replace(z,'chronicle.active=mobility>.26*N*N&&M<2*N;', 'chronicle.active=choose(5)?mobility>.15*N*N&&M<4*N:mobility>.35*N*N&&M<N;')
 z=replace(z,'   oldP=3+(frac<.45?-1:1)*1;', '   oldP=choose(5)?(frac<.45?3:5):(frac<.45?1:3);')
 z=replace(z,'  strength=.855;', '  strength=choose(6)?.904:.682;')
 z=replace(z,'int x=N-1-max(1,N/32);','int x=N-1-max(1,N/(choose(7)?15:53));')
 # 8 compare fixed posted prices with aggressively updated estimates
 # based on prices realized by the current accepted assignment.
 z=replace(z,'  double step=.05;\n  double blend=.92;', '  double step=choose(8)?.124:.022;\n  double blend=choose(8)?1.08:.72;')
 # 9 keep more mobility late. 10 increase frequency of reversals.
 z=replace(z,'fade=.058;', 'fade=choose(9)?.098:.052;')
 z=replace(z,' double reflect=.385;', ' double reflect=choose(10)?.247:.405;')
 z=replace(z,'    reflect+=.25;', '    reflect+=choose(10)?.17:.26;')
 # 11 Let an almost successful scanned triple enter chain repair using
 # the spare value of its weakest arc. Keep the original draw for the
 # complete solution. 12 transfer a stable block when trying a longer cut.
 z=replace(z,' int kept=-1;\n for(int t=0;t<multiK;t++){', ''' int kept=-1;double least=0.;
 for(int t=0;t<multiK;t++){''')
 z=replace(z,'  b>>=12;\n }\n if(kept<0)return false;', '''  if(choose(11)&&z>least-.46*(.001+38*min(.01,s.invQG))&&(z>least||kept<0)){
   least=z;kept=w;carry=coin;m.dGi=dg;m.dEi=dr;
  }
  b>>=12;
 }
 if(kept<0)return false;''')
 z=replace(z,'    if(k==a||k==b)continue;\n    Move h;', '''    if(choose(12)&&t>=0&&gap>1){
     int arc=side?j+coalFwd[yj]:i-coalBwd[xi];
     if(arc>=0&&arc<=N&&(side?arc-j:i-arc)>1&&(i<j||(j<arc&&arc<i)))k=arc;
    }
    if(k==a||k==b)continue;
    Move h;''')
 # 13 discard a continuation that the failure memo would reject at
 # the next level, keeping the second path available for a live branch.
 z=replace(z,'    // Pass the uncredited score down.', '''    if(choose(13)){
     auto hash=memo.mark(s,h);auto &mark=memo.saved[hash>>16];
     if(mark.when&&mark.key==hash&&tide.at-mark.when<(choose(3)?16000:1460)&&val<=mark.room+(choose(3)?.042:.009)*scal)continue;
    }
    // Pass the uncredited score down.''')
 # 14 assign greater weight to cost before the endpoint prices stabilize.
 z=replace(z,'initprice=.35,pEnd=0.747;', 'initprice=choose(14)?.68:.12,pEnd=0.747;')
 return z
def original():
 return rank(kagu(),128)
if __name__=='__main__':
 from cpu import cpumany
 from crossing import audit
 z=polar(original())
 if len(sys.argv)>1:
  cpumany({'polar':z})
  many({'polarAud':audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))})
 else:print(len(z),len(polar(original(),7)))
