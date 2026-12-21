"""Let Band offer legal routes while annealing can still build on them.
Optional feedback into history, the walk or the prefix archive. Use
one shared beam for both phases. Keep ordinary endgame as control."""
from foundry import *
def interleave(z,flag=None):
 live=flag is None
 def sub(a,h):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,h)
 code='''struct Spillway{
 int mode=0;
 double next=.39;
 COUNT
 bool pass(State&,RNG&,double);
} spillway;
'''
 code=code.replace('COUNT','int calls=0,record=0,moves=0,updates=0,history=0,checks=0;double spent=0,improvement=0;'if live else '')
 if live:
  sub(' propagateWindows();',' propagateWindows();spillway.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"spillway %ld %ld %d %d %d %d %d %d %.8f %.9f\\n",iters,accepted,spillway.calls,spillway.record,spillway.moves,spillway.updates,spillway.history,spillway.checks,spillway.spent,spillway.improvement);purse.reset();closeWindows();''')
 else:
  assert flag&1
  code=code.replace(' int mode=0;',f' static constexpr int mode={flag};')
 sub('struct Filter{',code+'struct Filter{')
 # A separate RNG does not move the live proposal sequence on a failed try.
 sub(' double nextMerge=.625;', ' RNG waveRng(rng.s^0x38056de1a3847395ULL);\n double nextMerge=.625;')
 observe='''   if(soft&&(spillway.mode&1)&&frac>=spillway.next&&frac<.964&&!BEST.p.empty()){
    const int opt=spillway.mode;
    double begin=elapsed();
    spillway.next+=opt&16?.053:.106;
    bool direct=(opt&2)&&!win.total&&s.cost<=B;
    State candidate=direct?s:BEST;
    double oldF=BEST_F;
    double width=(opt&32?.0085:opt&64?.0024:.0047)/(opt&16?2.:1.);
    if(spillway.pass(candidate,waveRng,min(deadline,begin+width/invDur))){
     RECORD
     if(opt&4){recent.save(candidate);chronicle.index();HISTORY}
     if((opt&8)&&candidate.F()-s.F()+pressure*win.total>(price-1.)*(candidate.cost-s.cost)*INV_B){
      s=candidate;win.total=0;win.init(s);tide.record(s);++accepted;UPDATES
     }
    }
    TIMING
   }
'''
 observe=observe.replace('RECORD','if(BEST_F>oldF){spillway.record++;spillway.improvement+=100.*(exp(BEST_F)-exp(oldF))/U;}'if live else '').replace('HISTORY','++spillway.history;'if live else '').replace('UPDATES','++spillway.updates;'if live else '').replace('TIMING','++spillway.calls;spillway.spent+=elapsed()-begin;'if live else '')
 if not live and not flag&4:observe=observe[:observe.index('     if(opt&4)')]+observe[observe.index('     if((opt&8)'):]
 if not live and not flag&8:observe=observe[:observe.index('     if((opt&8)')]+observe[observe.index('    }\n    \n   }'):]
 sub('   if(mainPass&&shortlist&&frac>=nextMerge',observe+'   if(mainPass&&shortlist&&frac>=nextMerge')
 impl='''static Band wave;
bool Spillway::pass(State&u,RNG&r,double stop){
 wave.width=mode&128?188:mode&256?48:100;
 wave.span=mode&512?112:72;
 wave.costPrice=1.;
 bool hit=false;
 while(elapsed()<stop){
  auto [l,h]=wave.select(u,r);
  double old=u.F();
  wave.scan(u,r,l,h,r.range(2),stop);
  if(u.F()>old+1.e-12){
   hit=true;
   if(!(mode&1024)&&net.n<Trellis::M-1){
    copy_n(u.p.data(),N,net.p[net.n++]);
    net.next+=(.985-net.start)/net.size;
   }
   CHECKS
  }
 }
 return hit;
}
'''
 impl=impl.replace('CHECKS','++moves;if(mode&8192){if(!validOrder(u.p)||fullCost(u.p)>B||abs(scoreF(u.p)-u.F())>1.e-8)abort();++checks;}'if live else '')
 sub('static void polish(State&',impl+'static void polish(State&')
 sub('    static Band w;\n    w.apply(cur,rng,TL*.98);','    wave.width=244;wave.span=112;wave.costPrice=1.;\n    wave.apply(cur,rng,TL*.98);')
 # Optionally recover the time from the end phase.
 if live or flag&2048:sub('   double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;', '   double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;\n   if(spillway.mode&2048)cutoff+=.026;')
 assert z.count('{')==z.count('}') and z.count('static Band ')==1
 return z
if __name__=='__main__':
 for j in [None,1,3,5,9,15,2063]:
  z=interleave(kagu(),j);print('Spillway',j,len(z))
  if j is None and 'inspect'not in os.environ:
   p=b/'spillway.cpp'
   if p.exists():assert p.read_text()==z
   else:p.open('x').write(z)
