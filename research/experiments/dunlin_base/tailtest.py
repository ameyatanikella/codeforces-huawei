"""Branch the tail of Dunlin from exactly the same route and RNG and score full completions.
Run each configuration for the original residual time, in shuffled order per input.
The printed solution is always the output from the Dunlin control branch.
"""
from lab import *
def make(bandpatch=None,modes=(0,1,2,3,4,5,6,7)):
 z=base()
 a=z.index('LX\nstruct Band{');b=z.index('static void polish',a)
 orig=z[a:b]
 fast=orig.replace('LX\nstruct Band{','HX\nstruct SwiftBeam{').replace(' Band(){',' SwiftBeam(){')
 def log(q):
  p=' void apply(State&s,RNG&rng,double stop){'
  q=q.replace(p,' int calls=0,wins=0;\n'+p)
  q=q.replace('   scan(s,rng,l,l+a,rng.range(2),stop);','   ++calls;double before=s.F();scan(s,rng,l,l+a,rng.range(2),stop);wins+=s.F()>before+1.e-12;')
  return q
 z=z[:a]+log(orig)+log(fast)+('' if bandpatch is None else log(bandpatch(fast)))+'LX\nstatic int polishLen=4;\n'+z[b:]
 old='for(int len=1;len<=4;len++)for(int dir=0;dir<2;dir++)'
 assert z.count(old)==1
 z=z.replace(old,old.replace('len<=4','len<=polishLen'))
 end=z.index(' const vector<int>&out=')
 i=z.index('    double preBF=BEST_F;')
 z=z[:i]+'''
    const State start=cur,oldBest=BEST;
    const double beforeF=BEST_F,left=clamp(.98*TL-elapsed(),.02,TL*.2);
    static Band standard;
    static SwiftBeam fast;
    State control;
    const RNG first=rng;
    int order[]={ORDER};
    RNG sortRng(rng.s^0x5131845);
    int count=sizeof(order)/sizeof(int);
    for(int k=count;k>1;k--)swap(order[k-1],order[sortRng.range(k)]);
    auto show=[&](double f){return 100.*exp(f)/U;};
    for(int idx=0;idx<count;idx++){
     int mode=order[idx];
     BEST=oldBest;BEST_F=beforeF;cur=start;rng=first;
     auto run=[&](auto&solver){
      solver.calls=solver.wins=0;solver.costPrice=1.;
      int width[]={244,244,340,244,160,340,244,244};
      solver.width=mode<8?width[mode]:244;
      double extra=mode==7?.11*TL:0.;
      double zero=elapsed(),stop=zero+extra+left;
      solver.apply(cur,rng,stop);
      double after=BEST_F,at=elapsed();
      if(net.n&&BEST_F>beforeF+1e-12&&at<stop+.010*TL){
       cur=BEST;
       net.solve(cur,min(stop+.012*TL,at+TL*.015),max(0,net.n-960));
      }
      double merge=BEST_F;
      polishLen=mode==3||mode==5?8:4;
      State s=BEST;
      polish(s,stop+.014*TL);
      if(elapsed()<stop+.020*TL){
       s=BEST;
       polish(s,stop+.020*TL);
      }
      if(!validOrder(BEST.p)||BEST.cost!=fullCost(BEST.p)||BEST.cost>B||abs(BEST_F-scoreF(BEST.p))>1e-9)abort();
      if(!mode)control=BEST;
      fprintf(stderr,"R %d %d %d %d %.6f %.6f %.10f %.10f %.10f %.10f\\n",mode,idx,solver.calls,solver.wins,at-zero,left,show(beforeF),show(after),show(merge),show(BEST_F));
     };
     DISPATCH
    }
    BEST=control;BEST_F=control.F();
    if(BEST.p.empty())abort();
   }
  }
 }
'''.replace('ORDER',','.join(map(str,modes))).replace('DISPATCH',('if(mode>=8){static AltBeam alt;alt.mode=mode;run(alt);}else 'if bandpatch else '')+'if(mode==6){double away=elapsed()+left;cur=BEST;if(net.n)net.solve(cur,away);int m=standard.tries;standard.tries=0;run(standard);standard.tries=m;}else if(mode)run(fast);else run(standard);')+z[end:]
 return z
def data(tag,n):
 raw=read([tag]);table={}
 for (t,c),r in raw.items():
  trials={}
  for line in (g/t/(c+'_'+n+'.log')).read_text().splitlines():
   if not line.startswith('R '):continue
   k,idx,calls,wins,consumed,left,b,band,merge,score=map(float,line.split()[1:])
   assert k not in trials
   trials[int(k)]=[calls,wins,consumed,left,b,band,merge,score]
  assert abs(trials[0][-1]-float(r[n]['points']))<1e-7,(trials[0],r[n])
  table[c]=trials
 return table
def show(tags,n):
 table=[t for s in tags for t in data(s,n).values()]
 print('Same-state trials',len(table),'mode ms calls wins total_beam extra_merge polish final_delta SE positive negative drop1')
 for k in sorted(table[0]):
  d=[25*(r[k][-1]-r[0][-1])for r in table]
  fields=[1000*st.mean(r[k][2]for r in table),st.mean(r[k][0]for r in table),st.mean(r[k][1]for r in table)]+[25*st.mean(r[k][j]-r[k][j-1]for r in table)for j in [5,6,7]]
  print(k,*['%.4f'%x for x in fields+[st.mean(d),st.stdev(d)/math.sqrt(len(d))]],sum(x>1e-7 for x in d),sum(x< -1e-7 for x in d),'%+.4f'%st.mean(sorted(d)[:-1]),flush=True)
if __name__=='__main__':
 new('tailtest',make(modes=(0,1,2,3,4,5,7)))
 compile_all('tailtest')
 trial('tailprobe','one',0,['tailtest'],3.4,31951)
 show(['tailprobe'],'tailtest')
