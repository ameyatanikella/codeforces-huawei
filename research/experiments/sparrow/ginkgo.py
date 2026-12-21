"""Balanced local ablations of search components. No switches are included
in a submission. Every pair of factors has all four levels equally often
on every family. Direct single omissions are separate from that contrast."""
from loon import *
switches=['learned_filter','memo','replies','retry','archive_cuts','price_relief','mirror',
'fan_scan','stagnation','long_drift','prices','arch','pivot','lift','early_merge','cycle_cache']
def ablate(z,mask=None):
 def sub(a,t,c=1):
  nonlocal z
  assert z.count(a)==c,(a,z.count(a))
  z=z.replace(a,t)
 def bit(name):
  j=switches.index(name)
  return ('hasPart('+str(j)+')')if mask is None else ('true'if mask>>j&1 else'false')
 def guard(key,old):
  sub(old,'if('+bit(key)+'&&'+old[3:])
 def choose(key,old,a,other):
  assert a in old
  sub(old,old.replace(a,'('+bit(key)+'?('+a+'):('+other+'))'))
 choose('learned_filter','if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump,win,pressure)&&precedenceBlock(s,m))','filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump,win,pressure)','d+grant>bump')
 guard('memo','if(cell.when&&cell.key==index')
 sub('turn(s,w,inv,-v);cell=', 'turn(s,w,inv,-v);if('+bit('memo')+')cell=')
 sub('tc=reply.entries(s,g,options,tc);','if('+bit('replies')+')tc=reply.entries(s,g,options,tc);')
 sub('reply.write(','if('+bit('replies')+')reply.write(',3)
 sub('const bool branch=depth&&!retried;','const bool branch='+bit('retry')+'&&depth&&!retried;')
 choose('archive_cuts','int tc=chronicle.moves(s,g,options,scene);','chronicle.moves(s,g,options,scene)','0')
 guard('price_relief','if(frac>=.12&&frac<.959)relief.update')
 guard('mirror','if(soft&&frac>=reflect')
 choose('fan_scan','chance=frac<.42?10:11;','frac<.42?10:11','0')
 sub('ratio*=flow.response;', 'if('+bit('stagnation')+')ratio*=flow.response;')
 guard('long_drift','if(frac>=startLag)ratio')
 sub('purse.sample(s);','if('+bit('prices')+')purse.sample(s);')
 guard('arch','if(soft&&frac>=archStart')
 guard('pivot','if(soft&&dual.mode')
 guard('lift','if(!m.type&&int(rng.s>>50&15)<liftR')
 guard('early_merge','if(mainPass&&shortlist&&frac>=nextMerge')
 sub('return at-full[index(s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi)]<=32;', 'return '+bit('cycle_cache')+'&&at-full[index(s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi)]<=32;')
 if mask is None:
  sub('static int N;', '''static unsigned liveParts;
static inline bool hasPart(int i){return (liveParts>>i)&1u;}
static int N;''')
  sub(' propagateWindows();',''' propagateWindows();
 int designRow=atoi(envs("MODE","0"));
 if(designRow>=32)liveParts=designRow==32?65535u:(65535u^(1u<<(designRow-33)));
 else{
  // A Hadamard matrix with randomized signs and columns, followed by
  // the negative of each row. Main effects are orthogonal to every
  // other main effect and to every two-factor interaction.
  RNG seedDesign((B^0x533771d8309aba13ULL)+rng.s);
  int cols[16];iota(cols,cols+16,0);
  for(int j=16;j>1;j--)swap(cols[j-1],cols[seedDesign.range(j)]);
  liveParts=unsigned((seedDesign.next()>>16)&65535u);
  for(int j=0;j<16;j++)
   if(__builtin_parity(unsigned((designRow>>1)&cols[j]))^(designRow&1))liveParts^=1u<<j;
 }
 fprintf(stderr,"ablate %d %u\\n",designRow,liveParts);''')
  sub('purse.reset();closeWindows();','fprintf(stderr,"metric %ld %ld\\n",iters,accepted);purse.reset();closeWindows();')
  for j in range(16):assert ('hasPart('+str(j)+')')in z
 return z
if __name__=='__main__':
 z=ablate(dunlin())
 print('ginkgo',len(z),z.count('hasPart('))
 if 'inspect'not in os.environ:(b/'ginkgo.cpp').write_text(z)
