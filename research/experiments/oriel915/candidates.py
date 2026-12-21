from publish import *
def oriel01():
 # Change the beam's final selection only. Keep the original annealing
 # trajectory, the two beam-width settings and the archive size.
 z=exactband(fastband(read('kagu')))
 return budget(z,'4.84')
def oriel02():
 # Lean search. Keep the trellis, focus the warm-up on cases that need
 # a feasible starting route, and reserve more of the budget for the walk.
 return budget(lean(),'4.84')
def loyalty(z):
 from guide import guide
 z=guide(z)
 z=rep(z,' int mode=0;double charge=0.,bias=0.,end=.91,start=.15;', ' void stamp(', ''' // Intermediate-frequency edges receive the largest search bonus.
 static constexpr double charge=-.08,end=.91,start=.15;
''')
 z=z.replace('!strength||!mode||','!strength||').replace('!mode||!count','!count')
 z=rep(z,'  double cost=charge*f*','  int n=min(count,T);','  double cost=charge*f*unit;\n')
 z=rep(z,'   unsigned q=junction[u][v];\n   double weak=', '   rebate[u][v]-=float(cost*weight*(m+bias));','   double weight=2*(1-m);\n')
 z=z.replace('float(cost*weight*(m+bias))','float(cost*weight*m)')
 z=rep(z,' relief.mode=atoi(envs("MODE","0"));', ' const double curve=', ' constexpr double interval=.016;\n')
 z=z.replace('void stamp(const State&s,double frac,double th)','void stamp(const State&s,double frac)').replace('void penalize(const State&s,double frac,double th)','void penalize(double frac)').replace('relief.stamp(s,frac,1./invT)','relief.stamp(s,frac)').replace('relief.penalize(s,frac,1./invT)','relief.penalize(frac)')
 return z
def oriel03():
 return budget(loyalty(lean()),'4.84')
def oriel04():
 # Cruise is the exact tested search policy. The production budget
 # is the same as for the first three Oriel submissions.
 from cruise import cruise
 assert (B/'cruise.cpp').read_text()==trial(cruise())
 return budget(cruise(),'4.84')
