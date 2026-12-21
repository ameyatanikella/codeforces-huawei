"""Allow a four-cut root to use the existing v38 continuation after a score miss."""
from profile import b,base
from branch import counts
def change(s,cfg=None):
 def pair(x,y):
  nonlocal s
  assert s.count(x)==1,x
  s=s.replace(x,y)
 def par(k,d):
  return str(cfg.get(k,d)) if cfg is not None else 'atof(envs("F_'+k+'","'+str(d)+'"))'
 pair('static bool chainStep(', 'template<bool wide=false> static bool chainStep(')
 pair(' turn(s,w,m,v);room-=v*pressure;\n int cuts[3]={m.a,m.a+m.c+1-m.b,m.c+1};',''' if constexpr(wide){applyMove(s,m);w.update(s,m,v);}
 else turn(s,w,m,v);
 room-=v*pressure;
 int cuts[wide?4:3]={m.a,m.a+m.c+1-m.b,m.c+1};
 if constexpr(wide){cuts[3]=m.c+1;cuts[2]=cuts[1];cuts[1]=m.a+m.c+1-m.j;}''')
 pair('if(L==m.a&&D-1==m.c&&C==cuts[1])','if(!wide&&L==m.a&&D-1==m.c&&C==cuts[1])')
 pair('if(chainStep(s,w,more,','if(chainStep<false>(s,w,more,')
 pair(' turn(s,w,inv,-v);return false;', ''' if constexpr(wide){
  inv.type=2;inv.j=cuts[2];applyMove(s,inv);w.update(s,inv,-v);
 }else turn(s,w,inv,-v);
 return false;''')
 pair(' const double lose=2.52;', ' const double gate4='+par('GRANT',.65)+',begin4='+par('BEGIN',.28)+',freq4='+par('FREQ',16)+',coin4='+par('COIN',1.0)+';\n const double lose=2.52;')
 pair('   if(d+coin+pressure*old<=0){rescue(0);continue;}', '''   if(d+coin+pressure*old<=0){
    if(m.type==2&&fraction>=begin4&&d+coin*coin4+gate4*scal>0&&int((rng.s>>39)&15)<freq4&&fourPrec(s,m)){
     prevDepth=fraction>=origin?layers:0;
     '''+('++x44;' if '++n44;' in s else '')+'''
     if(chainStep<true>(s,win,m,d+coin,price,pressure,prevDepth)){
      ++accepted;if(!win.total)offerBest(s);
     }
    }else rescue(0);
    continue;
   }''')
 return s
if __name__=='__main__':(b/'fourgate.cpp').write_text(change(counts(base())))
