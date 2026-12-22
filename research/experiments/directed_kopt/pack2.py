from compact import *
from shipping import publish
import orbit
def section(z,a,b):
 i=z.index(a);return z[i:z.index(b,i+1)]
def cut(z,a,b,t=''):
 x=section(z,a,b)
 return z.replace(x,t)
def restored():
 z=shrink(33,'hybrid')
 for a,b in [('static vector<int>assignment(','HX\nstruct State{'),(' double coverBound=0;',' if(N>10)jointSeeds(')]:
  idx=z.index(b)
  z=z[:idx]+section(base(),a,b)+z[idx:]
 return z
def fixed(s,omit=''):
 z=s
 if 'm'in omit and 'CW static void mergeChains'in z:
  z=cut(z,'CW static void mergeChains','CW static void frontierSearch')
  z=re.sub('   for[(]int pass=0;pass<8&&cur.cost>B.*','',z)
 if 'f'in omit:
  z=cut(z,'CW static void frontierSearch','CW static void exactBudget(')
  z=re.sub('^(?:   |    )(?:if[(]cur.cost>B[)])?frontierSearch[(].*','',z,flags=re.M)
 if 'p'in omit and 'struct Pivot{'in z:
  z=cut(z,'struct Pivot{','// Reversing the route')
  z=cut(z,'static constexpr int archEvery','struct Drift{')
  z=cut(z,' static Pivot dual;','RNG grow(')
  z=cut(z,'   if(soft&&frac>=archStart','   if(mainPass&&shortlist&&frac>=.08+memory0.seen')
 if 's'in omit:
  z=cut(z,'CW static bool smallSearch(','CW static void exactWindowDP')
  z=z.replace('bool exact=N<=10&&smallSearch(cur,TL*0.8);','bool exact=false;').replace('if(N<=10||elapsed()>=deadline)return;','if(elapsed()>=deadline)return;')
 if 'a'in omit:
  z=cut(z,'struct Dinic{','CW static void jointSeeds(')
  z=cut(z,' if(N>1)seeds.push_back({\n  "sidney"',' if(N>1)seeds.push_back({\n  "nn"')
 if 'b'in omit:
  z=cut(z,'CW static void exactBudget(','CW static')
  z=z.replace('  exactBudget(cur);','')
 if 't'in omit:
  z=z.replace('LX\nstruct Band{','HX\nstruct Band{')
  z=z.replace('};\nstatic void polish(', '};\nLX\nstatic void polish(')
 return z
def orbitfixed(m):
 z=orbit.build()
 z=cut(z,' auto&ex=orbit;',' purse.reset();closeWindows();')
 z=cut(z,'  if(plan&65536){','  return true;\n }\n bool extend')
 z=cut(z,' long long starts=0',' vector<int> proposal;')
 z=z.replace('used[L],plan=0;','used[L]; static constexpr int plan='+str(m)+';')
 z=z.replace('orbit.plan=atoi(envs("STUDY","0"));','')
 for x in ['++attempts;','++passed;','++starts;','++tries;','++subs[min(5,p)];','deep=max(deep,(long long)count);','double startCall=elapsed();','orbit.spent+=elapsed()-startCall;','if((plan&65536)&&(gain||risk||count!=1||abs(rebate)>1e-9))abort();']:
  assert x in z,x
  z=z.replace(x,'')
 z=z.replace('if(m==1&&verify())++got[min(5,count/2)];','if(m==1)verify();').replace('++got[min(5,count/2)];return true;','return true;')
 assert 'abort('not in z and 'STUDY'not in z
 return z
def checksize(name,z):
 sys.path.insert(0,'research/experiments/sparrow')
 from light import squeeze
 assert not Path('bin/sparrow',name+'.cpp').exists()
 try:squeeze(name,z,618,66290)
 except AssertionError:print('excess',name,flush=True)
if __name__=='__main__':
 print(len(restored()),len(shrink(33,'all')),len(orbitfixed(4)),flush=True)
 for n,z in [('measurelkr1',restored()),('measurelkr2',fixed(shrink(33,'all'),'msb')),('measurelkr3',fixed(orbitfixed(4),'mp'))]:checksize(n,z)
