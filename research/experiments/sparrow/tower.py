from stoop import *
def tower(z):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,b)
 sub('static bool retried;', (d/'tower.inc').read_text()+'\nstatic bool retried;')
 sub(' relief.init();double adjustAt=', ' tower.init();relief.init();double adjustAt=')
 sub('fraction=frac;', 'fraction=frac;tower.phase=frac;')
 sub(' if(g>0){\n  int u=s.p[g-1]', ''' unsigned mk=0;
 bool refuse=false;
 Tower::Mark *cache=g>0?tower.find(s,g,room,depth,mk,refuse):nullptr;
 double peak=-.34*scal;
 if(g>0&&!refuse){
  int u=s.p[g-1]''')
 sub('   if(gain<=bound)continue;\n   // Equal triples','''   if(gain<=bound)continue;
   peak=max(peak,gain);
   // Equal triples''')
 sub('    reply.write(reply.record(s,h,g));','    tower.update(cache,mk,room,peak,true);reply.write(reply.record(s,h,g));')
 assert z.count('reply.write(way);return true;')==2
 z=z.replace('reply.write(way);return true;', 'tower.update(cache,mk,room,peak,true);reply.write(way);return true;')
 sub(' Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];',' if(!refuse)tower.update(cache,mk,room,peak,false);\n Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];')
 sub('turn(s,w,inv,-v);cell={index,tide.at,budget};return false;', 'turn(s,w,inv,-v);if(!refuse||!(tower.mode&268435456))cell={index,tide.at,budget};return false;')
 sub('purse.reset();closeWindows();','tower.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':(b/'tower.cpp').write_text(tower(ibis()))
