from pack2 import *
import predict
from replaylink import data
def trained(m=264,active=False,parent=None):
 z=parent or base()
 if active:
  z=shrink(33,'all')
  z=cut(z,'struct Near{','struct Exchange{')
 params=list(map(float,(k/'coefs.txt').read_text().split()))
 z=predict.build(params,z)
 def sub(a,b='',n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,b)
 z=cut(z,' forecast.method=atoi',' static Pivot dual;')
 z=cut(z,'fprintf(stderr,"forecast',' purse.reset();closeWindows();')
 sub(' int method=0,calls=0;',' static constexpr int method='+str(m)+';')
 sub(' double spent=0,blend=0;')
 sub('  if(!method)return;')
 sub('  auto t0=elapsed();r.update(s);','  r.update(s);')
 sub('  blend=method&1?.45:method&2?.85:method&4?.16:0.;')
 sub('  ++calls;enabled=true;spent+=elapsed()-t0;','  enabled=true;')
 sub('  if(forecast.enabled&&forecast.blend)value+=(forecast.blend)*(forecast.model[u][v]-(i+1==j?2.:0.)-value);')
 sub('  double amount=method&128?.33:method&256?1.:.69;','  double amount=1.;')
 sub('  if(orig< -1.e3||!enabled||(back?method&8:method&16))return orig;', '  if(orig< -1.e3||!enabled'+('||back' if m&8 else '')+')return orig;')
 sub(' static constexpr int method='+str(m)+';')
 sub('  double amount=1.;\n  return orig*(1-amount)+amount*(.18*r.unit*model[u][v]);','  return .18*r.unit*model[u][v];')
 z=cut(z,'   double simple=','  }\n\n  enabled=true;','   model[u][v]=fitted;\n')
 sub('   auto f=p.f;\n   double fitted=0;', '   auto f=p.f;\n   double fitted=0;')
 if active:
  sub(' Cover c;Near q;',' Cover c;Near&q=forecast.r.alpha;')
  z=cut(z,'  if(!ready||mirrored!=orientation){','  c.win=&w;', '  if(!forecast.enabled)return 0;\n')
  sub(' bool orientation=false,ready=false;')
  sub('  constexpr int count=18;', '  constexpr int count=5;')
  sub('   model[u][v]=fitted;', '''   model[u][v]=fitted;
   // Reuse these scores as the proposal priorities of the open chain.
   r.alpha.next[u].add(v,float(-.15*fitted));
   r.alpha.prev[v].add(u,float(-.15*fitted));''')
  sub('  r.update(s);','  r.update(s);\n  for(int v=0;v<=N;v++)r.alpha.next[v].m=r.alpha.prev[v].m=0;')
  sub('   next[u].add(v,float(d+mix*q));prev[v].add(u,float(d+mix*q));')
 else:
  z=cut(z,' struct List{',' double pi[L],mu[L],')
  sub('   next[u].m=prev[u].m=0;')
  sub('   next[u].add(v,float(d+mix*q));prev[v].add(u,float(d+mix*q));')
 assert not any(x in z for x in ('STUDY','method&','fprintf(stderr','abort();'))
 assert z.count('{')==z.count('}'),(z.count('{'),z.count('}'))
 return z
def batch():
 return {'pathlk09':fixed(trained(),'m'),'pathlk10':fixed(trained(256),'m'),'pathlk11':fixed(trained(264,True),'mpbs')}
def hold(names):
 tags=[]
 for nm,group,budget in [('lkrank1','arena1',2.36),('lkrank2','arena2',3.4)]:
  trial(nm,group,0,list(names)+['judge403035776','pathlk07'],budget,32614)
  tags.append(nm);report(tags,list(names));data(tags,list(names))
if __name__=='__main__':
 x=batch();publish(x,goal=66290);hold(x)
