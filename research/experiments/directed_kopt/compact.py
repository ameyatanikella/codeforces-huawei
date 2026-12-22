"""Publish an asymmetric sequential exchange solver with the original Dunlin input and search state.
Remove trial switches, diagnostics and methods that are disabled in each compiled variant."""
from coupled import *
def shrink(m,layout='tail',builder=solver):
 z=builder(m)
 def sub(a,b='',cnt=1):
  nonlocal z
  assert z.count(a)==cnt,(a,z.count(a))
  z=z.replace(a,b)
 def cut(a,b,y=''):
  nonlocal z
  i=z.index(a);j=z.index(b,i+1)
  z=z[:i]+y+z[j:]
 cut(' struct Stats{',' void init(const State&s,RNG&r,double cut=')
 for a in ['  ++stats.checks;', '  ++stats.legal;', '  if(type>=2)++stats.patched;', '  ++stats.starts;','     ++stats.closed;++stats.checks;','++stats.steps;', '    ++stats.multi;', '    ++stats.elite;', '     ++stats.wins[kind];stats.longest=max(stats.longest,order);']:
  sub(a,cnt=2 if 'stats.legal' in a else 1)
 sub(' double charged=0;\n int episodes=0,passed=0;','')
 sub(' unsigned walked=0;','')
 sub('  ++episodes;','');sub('  passed+=hits;','')
 sub(' int kind,order,from=0;','')
 sub('kind=order=0;','')
 sub('kind=type;','');sub('kind=0;','')
 sub('order=c.edges-(c.to[0]==0)-(c.to[N]==N);','',2)
 if not(m&4096):
  cut(' // Factor a donor path',' void begin(State&')
  cut('   if((plan&4096)','    int root=r.range(N+1);','   {\n')
  sub(' void begin(State&s,RNG&r,int rounds=15,double local=.65,double mix=.2){\n  init(s,r);q.build(s,rounds,local,mix);\n }','')
 else:
  cut(' void begin(State&',' static constexpr int plan=')
  sub('(plan&4096)&&!i','!i')
 if not(m&64):
  cut(' struct Pair{int i,j;double key;};',' double kick=')
  sub('    if(partCount<=repair&&gen->uni()<prob){\n     patch(partCount,3,2);\n     if(!proposed.empty())break;\n     label();\n    }','')
  sub('   if(partCount>1){\n\n\n   }','')
  if m&4096:sub('    else if(pieces<=repair)patch(pieces,5,3);','')
  if not(m&4096):cut(' void test(int type)',' double kick=')
 if not(m&8192):cut('    if(plan&8192){','    result=chain(')
 sub('  if(!plan||s.cost>B||frac<(plan&8?.08:plan&16?.50:.24)||frac>.957)return 0;',f'  if(s.cost>B||frac<{.08 if m&8 else .50 if m&16 else .24}||frac>.957)return 0;')
 sub('  int count=(plan&1)?18:(plan&2)?64:6;',f'  constexpr int count={18 if m&1 else 64 if m&2 else 6};')
 sub('  mode=(plan&32)?3:103;repair=(plan&64)?2:0;prob=.08;degree=10;depth=(plan&128)?51:25;',f'  mode={3 if m&32 else 103};repair={2 if m&64 else 0};prob=.08;degree=10;depth={51 if m&128 else 25};')
 sub('  margin=.40;kick=(plan&256)?.48:.23;',f'  margin=.40;kick={.48 if m&256 else .23};')
 sub('plan&512?2:11',str(2 if m&512 else 11))
 sub('!(plan&1024)',str(int(not(m&1024))))
 sub('(plan&4?.38:plan&2048?1.4:.82)',str(.38 if m&4 else 1.4 if m&2048 else .82))
 sub(' static constexpr int plan='+str(m)+';','')
 if layout in ['tail','hybrid','plain']:
  cut('static vector<int>assignment(','HX\nstruct State{')
  cut(' double coverBound=0;',' if(N>10)jointSeeds(')
 if layout in ['tail','lk']:
  cut('static uint16_t netEdgeFreq','LX\nstruct Band{')
  cut('LX\nstruct Band{','static void polish(','LX\n')
  cut('   double cutoff=N>=150','   anneal(cur,rng,','   double cutoff=.948;\n')
  cut('    double tm=elapsed();','   }\n  }\n  State s=BEST.p.empty()', '    if(net.n)net.solve(cur,TL*.981);\n')
 if layout=='hybrid':
  cut('struct Pivot{','// Reversing the route')
  cut('static constexpr int archEvery','struct Drift{')
  cut(' static Pivot dual;','RNG grow(')
  cut('   if(soft&&frac>=archStart','   if(mainPass&&shortlist&&frac>=.08+memory0.seen')
 if layout in ['hybrid','plain']:
  cut('CW static void mergeChains','CW static void frontierSearch')
  sub('   for(int pass=0;pass<8&&cur.cost>B&&elapsed()<TL*0.18;++pass)mergeChains(cur,rng,0,N,1e6);','')
 assert not any(x in z for x in ['STUDY','stats.','fprintf(','abort();','plan&'])
 assert z.count('{')==z.count('}')
 return z
def view():
 for m in (1,65,4097):
  for l in ['tail','lk','hybrid','all']:
   try:
    x=shrink(m,l)
    print(m,l,len(x),flush=True)
   except Exception as ex:
    print('Error',m,l,ex)
    if m==1 and l=='tail':raise
if __name__=='__main__':view()
