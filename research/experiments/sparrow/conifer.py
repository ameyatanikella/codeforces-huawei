"""Test when to spend search time on chains, exploratory motion, and
discounting edge losses. The randomized design is for local work only."""
from summit import *
from pathlib import Path
axes=['motion','loss','cuts','rescue','rebate']
phaseNames=[k+str(i) for k in axes for i in range(3)]+['cool']
assert len(phaseNames)==16
def transform(z,config=None):
 live=config is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 def level(k,x,lo,hi):
  i=axes.index(k)*3
  if live:return f'conifer.get({i},{x},{lo},{hi})'
  w=config.get(k)
  if not w:return x
  assert len(w)==3,(k,w)
  return f'(frac<.32?{w[0]}:frac<.72?{w[1]}:{w[2]})'
 if live:
  # Preserve pair complements, independently permute and flip factors
  # for every fresh instance. Use a different stream than Hemlock's.
  g=design(kagu());h=g[g.index('struct Hemlock{'):g.index('static int N;',g.index('struct Hemlock{'))]
  h=h.replace('Hemlock','Conifer').replace('hemlock','conifer').replace('0x4178aa5fc2e9b32d','0x6327ba9183ef42a9')
  h=h.replace(' int row=0;', ''' int row=0,phase=0;
 template<class T>T get(int i,T m,T a,T b)const{return select(i+phase,m,a,b);}
 void check(int j,long it,long ac,double f,double best,double score,double units){
  if(j==phase)return;
  fprintf(stderr,"stage %d %ld %ld %.7f %.12f %.12f\\n",phase,it,ac,f,100.*exp(best)/units,100.*exp(score)/units);
  phase=j;
 }''')
  sub('static int N;',h+'static int N;')
  sub(' propagateWindows();',' propagateWindows();conifer.start(B+rng.s);')
  sub('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   conifer.check(frac<.32?0:frac<.72?1:2,iters,accepted,frac,BEST_F,s.F(),U);''')
  sub('purse.reset();closeWindows();','conifer.check(3,iters,accepted,1.,BEST_F,s.F(),U);purse.reset();closeWindows();')
 def ifdo(k,a,t):
  if live or k in config:sub(a,t)
 ifdo('motion','    int changes=0;\n    for(int i=0;i<N;i++){','    if(mainPass&&shortlist)target*='+level('motion','1.','.74','1.35')+';\n    int changes=0;\n    for(int i=0;i<N;i++){')
 ifdo('rescue','.72*(.45+frac)',level('rescue','.72','.53','.91')+'*(.45+frac)')
 ifdo('rebate','strength=.855;', 'strength='+level('rebate','.855','.745','.965')+';')
 # Set per-stage values in the 256-step update, never in chainStep.
 extra=''
 if live or 'loss'in config:extra+='limitR='+level('loss','.34','.22','.46')+';'
 if live or 'cuts'in config:extra+='nextK='+level('cuts','30','22','38')+';'
 if extra:sub('   layers=frac<.44?12:12;', '   '+extra+'\n   layers=frac<.44?12:12;')
 ifdo('cool','const double curve=0.11,cooldown=1,','const double curve=0.11,cooldown='+('conifer.select(15,1.,.89,1.11)'if live else config.get('cool','1.'))+',')
 assert z.count('{')==z.count('}')
 if not live:assert 'conifer' not in z
 return z
def nene():
 # Test the two strongest changes on Dunlin with no extra mechanisms.
 return dunlin().replace('fade=.058;', 'fade=.088526;')
def kea():
 # More breadth during exploration, fewer discounted edges later.
 return transform(dunlin(),dict(motion=('1.04','1.24','1.37'),loss=('.40','.33','.245'),
                      cuts=('34','26','22'),rebate=('.89','.80','.74')))
def puffbird():
 # Give up less in the middle, then let repairs pay for final improvements.
 return transform(dunlin(),dict(motion=('.94','1.15','1.20'),loss=('.275','.32','.44'),
                         rescue=('.63','.69','.86'),cuts=('22','26','34'),rebate=('.78','.80','.89')))
if __name__=='__main__':
 if not sys.argv[1:]:
  z=transform(dunlin())
  print('conifer',len(z),flush=True)
  p=b/'conifer.cpp'
  if p.exists():assert p.read_text()==z
  elif 'inspect'not in os.environ:p.open('x').write(z)
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert 'conifer'not in z and 'hemlock'not in z and 'envs("MODE"'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
