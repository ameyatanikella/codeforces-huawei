"""Explore what controls long-lived changes at fixed runtime."""
from firstdesign import moves
from design_tools import *
n='lkmotion'
axes=['level_end','curve_mid','level_start','high_gate','more_help','more_limit',
      'more_weak','early_depth','late_depth','direct_reopen','late_finish',
      'price_decay','late_quench','survivors','new_links','heat_stall']
study=Study(n,axes)
def build():
 z=options(moves())
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('curve=0.11,cooldown=1','curve=on(1)?.45:-.4,cooldown=1')
 sub('fade=.058;', 'fade=on(0)?.168:.072;')
 sub('factor=1.82,initprice=.35,pEnd=0.747;', 'factor=on(2)?2.08:1.40,initprice=.52,pEnd=on(11)?.88:.56;')
 sub('.72*(.45+frac)','(on(3)?1.03:.68)*(.45+frac)')
 sub('  strength=.855;', '  strength=on(4)?.82:.56;')
 sub('  limit=.70*unit;', '  limit=(on(5)?.91:.48)*unit;')
 sub('  int x=N-1-max(1,N/32);', '  int x=N-1-max(1,N/(on(6)?17:46));')
 sub(' double reflect=.385;', ' double reflect=.43;')
 sub('   layers=frac<.44?12:12;', '   layers=frac<.55?(on(7)?11:4):(on(8)?14:6);')
 sub('   if(!m.type){turn(s,win,m,diff);}', '''   if(!m.type){
    bool done=false;
    if(on(9)&&fraction>=origin&&fraction<.955&&d<pressure*diff){
     prevDepth=layers;
     done=chainStep(s,win,m,pressure*diff,price,pressure,prevDepth);
    }
    if(!done)turn(s,win,m,diff);
   }''')
 sub(' double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;', ' double cutoff=(N>=150&&mobility>.22*N*N&&M<3*N?.91:.82)+(on(10)?.041:-.03);')
 sub(' double ema=-1;\n int hist[505];', ''' double ema=-1;
 double lastRecord=.15,observed=BEST_F;
 int hist[505];''')
 sub('    int changes=0;', '''    if(on(12)&&frac>.79)target*=exp(-9.*(frac-.79));
    // Use a running record clock. While a better schedule is being
    // discovered, spend a little more of the budget extending it.
    if(BEST_F>observed+1.e-9){observed=BEST_F;lastRecord=frac;}
    if(on(15)&&frac<.91)target*=exp(clamp((frac-lastRecord-.028)*6.,-.18,.52));
    int changes=0;''')
 sub('if(frac>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens);','''if(frac>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,on(13)?1.55:.47);
     if(on(14)&&frac>.25&&frac<.91){
      // Discount activity if the same links keep reappearing.
      double aim=.125*pow(.12,frac);
      ratio*=clamp(pow((flow.nov+.017)/(aim+.017),.48),.66,1.48);
     }''')
 return z
if __name__=='__main__':
 if len(sys.argv)>1:study.report(sys.argv[1:])
 else:
  write(n,build());cc(n)
  study.run('lkmotion_a','balance64',49276911)
  from sequential import run
  run('aftermotion')
