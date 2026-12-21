from kagu import *
def equip(z,mode=None):
 def sub(a,r):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,r)
 src=(d/'equinox.inc').read_text()
 if mode is not None:
  src=src[:src.index(' int mode=')]+f' static constexpr int mode={mode};\n'+src[src.index(' State hold;'):]
  src=src.replace('  if(mode&1048576){audit(s);audit(hold);}','').replace('begun++;','').replace('fast++;','')
  src=src[:src.index('   if(hot){')]+src[src.index('   if(quit)replace='):]
  src=src.replace('promoted+=!replace;','')
 else:
  sub(' const double curve=0.11,',' equinox.setup();\n const double curve=0.11,')
  sub('purse.reset();closeWindows();','equinox.show(iters,accepted);purse.reset();closeWindows();')
 sub('static void anneal(',src+'\nstatic void anneal(')
 sub('mirror(s,win,shortlist);chronicle.index();','mirror(s,win,shortlist);equinox.flip();chronicle.index();')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   if(soft&&iters&&!(iters&8191))equinox.change(s,win,iters,frac,price,pressure,adj,ema,1./(T0*pow(Tend/T0,frac)*exp(adj)),hist);
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&equinox.hot)invT/=equinox.ratio();''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 z=equip(kagu())
 print('equinox',len(z))
 if 'inspect'not in os.environ:(b/'equinox.cpp').write_text(z)
