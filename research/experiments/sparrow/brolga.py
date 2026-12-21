"""Trade the two-sided joins for exact reordering of a few chosen
mobile fragments. Preserve the original small and budget fallbacks."""
from kagu import *
from linden import solve_live
def reorder(z,count=5,width=2,from0=.29,period=16384,spread=4,ratio=.07,all_slots=False):
 z=solve_live(z)
 def put(a,r):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,r)
 def cut(a,e,r=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  i=z.index(a);j=z.index(e,i)
  z=z[:i]+r+z[j:]
 cut('// Enumerate the two boundaries','// Reversing the route')
 cut('// Take a candidate arc','struct Drift{')
 cut(' static Pivot dual;',' for(;;iters++){')
 cut('   if(soft&&frac>=archStart','   if(mainPass&&shortlist&&frac>=.08')
 put('linden.show(iters,accepted);','')
 put(' int order[L],value[L],bestOrder[L];',' int order[L];')
 put('limit=0,calls=0,attempts=0;','limit=0;')
 put('stop[L],mobile[L],anchor[L];','stop[L],anchor[L];')
 cut(' double posFee[2]',' double link(int u,int v)const{',f''' static constexpr int period={period},count={count},width={width},spread={spread},kmax=5;
 static constexpr double strength=.39,noise=.076,from={from0},till=.975;
 double spent=0,ratio=0,fee=0,rate=0,inv=0;
 bool soft=false;
 RNG rng{{883145970011ULL}};
 void init(double tl){{ratio=tl*{ratio};}}
''')
 put('BADN&&!(mode&67108864)&&','BADN&&')
 cut('   if(scheme==3','   int x=a(s,l)')
 put('    if(mode&268435456)score=rng.uni();','')
 cut('   if(scheme==2){','    if(x!=N)for(int j=0;j<min(PREFN[x],kmax);j++){','   {\n')
 put('recent.count>2&&!(mode&536870912)','recent.count>2')
 put('   while(j<N&&!used[j]&&!anchor[j]&&!(mode&1073741824))j++;','' if all_slots else '   while(j<N&&!used[j]&&!anchor[j])j++;')
 for txt in ['++reached;','++edges;','full++;','attempts++;','++skips;','++calls;','better+=net1>1.e-12;']:put(txt,'')
 cut(' double verifyLayout(',' bool optimize(State&')
 cut('  int candidate[L];','  double before=s.F();State next;', '''  int candidate[L],pos=0,pay=0;
  for(int j=0;j<h+n;j++){
   const Block&q=blocks[order[j]];
   for(int k=q.l;k<q.r;k++){
    int u=s.p[k];candidate[pos]=u;
    pay+=w.multiplier[u]*w.distance(u,pos);pos++;
   }
  }
  if(pos!=N||equal(s.p.begin(),s.p.end(),candidate))return false;
''')
 cut('  if(inspect){','  if(next.cost>B)return false;')
 cut('  if(!pay&&next.F()>BEST_F','  if(net1+heat', '''  if(!pay){
   if(!validOrder(next.p))return false;
   offerBest(next);
  }
''')
 put('  if(!pay&&!validOrder(next.p))abort();','')
 cut('  ++adopted;','  return true;')
 put('if(!mode||frac<from','if(frac<from')
 put('((mode&15)==13?0.:.58)','.58')
 cut(' void offline(State&','} linden;')
 assert z.count('{')==z.count('}') and 'getenv("MODE")' not in z
 assert not any(s in z for s in ['Pivot','linden.show','skips;','dual.drive','archStart','verifyLayout'])
 return z
def empty():
 z=kagu()
 def cut(a,e):
  nonlocal z
  i=z.index(a);z=z[:i]+z[z.index(e,i):]
 cut('// Enumerate the two boundaries','// Reversing the route')
 cut('// Take a candidate arc','struct Drift{')
 cut(' static Pivot dual;',' for(;;iters++){')
 cut('   if(soft&&frac>=archStart','   if(mainPass&&shortlist&&frac>=.08')
 assert 'Pivot'not in z and 'archStart' not in z and z.count('{')==z.count('}')
 return z
def brolga():return reorder(kagu())
def francolin():return reorder(kagu(),3,2,.29,8192,4,.053,True)
def kiskadee():return reorder(kagu(),7,4,.47,32768,2,.089)
if __name__=='__main__':
 for name in sys.argv[1:]:
  if name=='linden0':
   z=empty();p=b/'linden0.cpp'
   if not p.exists():p.open('x').write(z)
   else:assert p.read_text()==z
   continue
  z=globals()[name]()
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,575,67300)
