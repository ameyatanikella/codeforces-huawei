from group_moves import *
def first():
 assert (root/'research/sources/former_names/solver_pathlk36.cpp').read_text()==deepMove(32)
 a=freeze(1040,extra=True)
 assert (root/'research/sources/former_names/solver_pathlk34.cpp').read_text()==a
 # Keep the descent of a regular proposal as the fallback, and use the
 # five-cut neighborhood on either of the two entry paths.
 old='   if(!m.type){turn(s,win,m,diff);}'
 new=section(deepMove(32),'   if(!m.type){\n    // Keep the accepted proposal','\n   else{applyMove(s,m);win.update(s,m,diff);}')
 c=(root/'research/sources/former_names/solver_pathlk47.cpp').read_text()
 assert a.count(old)==c.count(old)==1
 b=a.replace(old,new)
 assert b.count('done=chainStep(s,win,m,pressure*diff')==1
 return {'pathlk48':combine(8,deepMove(32)),'pathlk49':c.replace(old,new),'pathlk50':b}
def ship():
 assert len(read(['lkrelinkproof']))==16
 assert len(read(['lkduplexproof']))==14
 assert len(read(['lkcarrierproof']))==14
 assert len(read(['lksplitproof']))>=12
 x=first()
 check(x)
 if not all((g/q).exists()for q in x):
  for name in list(x):
   label='measurefirst'+name;dst=root/'bin/sparrow'/(label+'_min.cpp')
   if not dst.exists():checksize(label,x[name])
   z=dst.read_bytes();print('CRLF',name,len(z)+z.count(b'\n'))
   if len(z)+z.count(b'\n')>65536:del x[name]
 return commit(x)
if __name__=='__main__':print(ship())
