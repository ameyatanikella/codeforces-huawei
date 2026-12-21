"""Compute endpoint prices once after warm-up and distribute the realized bill.
The charge directs requests and the choice of a damaged arc only."""
from profile import b,base
import defect
from branch import counts
def edit(s,conf=None):
 params={'DELAY':.21,'ANCHOR':4,'ANGLE':0,'BILL':1.,'SPLIT':.45,'TAX':.5,'MIX':0.,'RISK':1.,'COOL':1.1,'WEAK':0.,'EXTRA':0.,'CUT':1.,'SORT':0,'KEEP':0}
 cfg=params|conf if conf is not None else None
 t=defect.change(s,cfg)
 val=lambda k:str(cfg[k]) if cfg is not None else 'J'+k
 names=''
 if cfg is None:
  for k,v in list(params.items())[3:]:
   typ='int'if type(v)is int else 'double'
   names+='static const '+typ+' J'+k+'='+('atoi'if typ=='int'else'atof')+'(envs("J_'+k+'","'+str(v)+'"));\n'
 def sub(a,g):
  nonlocal t
  assert t.count(a)==1,a
  for k in params:g=g.replace('$'+k,val(k))
  t=t.replace(a,g)
 sub('struct Dual44 {',names+'struct Dual44 {')
 sub(' double slope;\n void prepare', ''' double row[505]={},col[505]={},obs[505]={};
 double slope;
 void prepare''')
 sub('  slope=s.invQG;','  slope=s.invQG/$RISK;')
 sub('  arcs(slope,.5);','  arcs(slope,$TAX);')
 sub('  return sum*.5;','  return sum*.5*$BILL;')
 sub('   double z=regret(s,k)/unit;', '''   int v=s.p[k];
   double h1=endpoint(s,k-1),h2=endpoint(s,k);
   double z=regret(s,k)/unit;
   row[u]=$SPLIT*(min(.75*unit,h1)-mu[u])+$MIX*res[u];
   col[v]=$SPLIT*(min(.75*unit,h2)-nu[v])+$MIX*bid[v];
   if($SORT==1)z+=clamp((sv(u,v)*slope-.002*rv(u,v))*(-.23)/unit,-.6,.6);
   if($SORT==2)z-=1.23*min(2.,obs[u]);
   obs[u]+=($COOL*.1)*(z-obs[u]);''')
 sub('  if(z<low)g=k,low=z;', '''  z-=finder.row[x]+finder.col[y];
  if(z<low)g=k,low=z;''')
 sub('    return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);','    return q+$WEAK*(finder.row[x]+finder.col[y])-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);')
 sub(' if(heat>.5&&N>=50)finder.prepare(s);','')
 t=t.replace(')finder.observe(s,scale);','){if(!finder.periods)finder.prepare(s);finder.observe(s,scale);}')
 if cfg is not None and cfg['WEAK']==0:
  t=t.replace('q+0.0*(finder.row[x]+finder.col[y])-', 'q-')
 return t
if __name__=='__main__':
 t=edit(counts(base()))
 (b/'directed.cpp').write_text(t)
