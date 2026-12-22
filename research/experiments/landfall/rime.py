from build import *
def prune(s):
 # Before a rotation, the block's leading endpoint moves by d.
 # Once that fails, this block cannot move farther in this direction.
 # Each new displaced job also moves by len for all longer rotations.
 s=replace(s,'   if(m.a<0||m.c>=N||m.b>m.c)break;','''   if(m.a<0||m.c>=N||m.b>m.c)break;
   if(dir==0?(hi[s.p[a]]<a+d||lo[s.p[m.c]]>m.c-len)
            :(lo[s.p[a]]>a-d||hi[s.p[m.a]]<m.a+len))break;''')
 # The first polish loops until no improvement or the time limit.
 # A repeat is useful only on reaching the deadline or if no offer
 # was possible (infeasible case). An elapsed test keeps the time bound.
 s=replace(s,'  if(!BEST.p.empty()&&elapsed()<TL){','  if(!BEST.p.empty()&&elapsed()>=TL*.994&&elapsed()<TL){')
 return s
def adapt(s):
 # Alternate phases of probing more endpoints and deeper rotations.
 # Do not change the annealing phase or the shortlist it uses.
 s=replace(s,' for(int reps=0;elapsed()<stop;reps++){',''' for(int reps=0;elapsed()<stop;reps++){
  stepK=invK=1+r.range(12);
  nextK=4*stepK*(1+r.range(GAP));''')
 return s
f=Path('research/sources/former_names/solver_frost.cpp').read_text()
save('rime',adapt(prune(f)))
save('rimeproof',adapt(prune(Path('bin/stride/frostproof.cpp').read_text())))
# Keep the common generator function for subsequent direct comparisons.
