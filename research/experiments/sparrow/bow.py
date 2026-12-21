"""Use reverse pairs as requests for a five-cut neighborhood.
L X Y R -> X R L Y. Also test choosing strong remaining links during
removal of L and R as an alternative to choosing their sizes at random."""
from loon import *
def bend(z,fixed=None):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 sub(' static void apply(State&s,WindowPenalty&w,const Pick&ans){',' static void apply(State&s,WindowPenalty&w,const Pick&ans,bool crossing=false){')
 sub('  if(m.j>h)rotate(b+h,b+m.j,b+m.c+1);','''  if(m.j>h)rotate(b+h,b+m.j,b+m.c+1);
  if(crossing)rotate(b+(h-(m.b-m.a)),b+h,b+(h+(m.c+1-m.j)));''')
 src=(d/'bow.inc').read_text()
 if fixed is not None:
  src=src[:src.index(' int mask=')]+f' static constexpr int mask={fixed};\n'+src[src.index(' int select('):]
  if not(fixed&32):
   src=src[:src.index(' int select(')]+src[src.index(' bool go('):]
   src=src[:src.index('  if(mask&32)')]+src[src.index('  int a=rev'):]
  if not(fixed&16):
   src=src[:src.index('  if((mask&16)')]+src[src.index('  int i=s.pos'):]
  src=src[:src.index('   if(audit){')]+src[src.index('   if(!ok||!legal'):]
  src=src.replace('!audit&&','')
  src=re.sub(r'(?m)^ *(?:tries\[|choices\[|scan\[|wins\[|bool audit=|if\(s.F\(\)>BEST_F\)newBest).*\n','',src)
  assert 'audit'not in src
  z=z[:z.index('static bool arch(')]+src+z[z.index('struct Drift{'):]
  sub('accepted+=arch(s,win,rng,invT,price,pressure);','accepted+=bow.go(s,win,rng,invT,price,pressure);')
  if fixed&4096:sub('archEvery=32,','archEvery=128,')
  if fixed&8192:sub('archEvery=32,','archEvery=8,')
  if fixed&16384:sub('archStart=.29','archStart=.055')
 else:
  sub('struct Drift{',src+'\nstruct Drift{')
  sub(' const double curve=0.11,',' bow.init();\n const double curve=0.11,')
  sub('   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))\n    for(int j=0;j<max(1,256/archEvery);j++)accepted+=arch(s,win,rng,invT,price,pressure);','''   if(soft&&frac>=(bow.mask&16384?.055:archStart)){
    int k=bow.mask&4096?128:bow.mask&8192?8:archEvery;
    if(!(iters&(k-1))&&!(bow.mask&131072))for(int j=0;j<max(1,256/k);++j){
     if(bow.mask&32768)accepted+=arch(s,win,rng,invT,price,pressure);
     else accepted+=bow.go(s,win,rng,invT,price,pressure);
    }
   }''')
  sub('purse.reset();closeWindows();','bow.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 for k in [None,1,3,17,33,49,17697]:
  z=bend(dunlin(),k)
  assert z.count('{')==z.count('}') and (k is None)==('bow.show('in z)
  print(k,len(z))
  if k is None:(b/'bow.cpp').write_text(z)
