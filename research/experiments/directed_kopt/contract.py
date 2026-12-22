"""Multi-level search on a quotient of the current path."""
from matched import compare as show_paired
from extensions import *
from balanced_clock import test
n='lkcontract'

def design(mode=None,parent=None):
 z=parent or extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;',source('lump')+'static bool retried;')
 sub('static bool chainStep(', 'template<bool group=false>static bool chainStep(')
 assert z.count('chainStep(s,w,')==3
 z=z.replace('chainStep(s,w,','chainStep<group>(s,w,')
 sub('  int n=min(invK,nr[v]);','''  int n=min(invK,nr[v]);
  if constexpr(group)limit=min(lump.no[u],stepK),n=min(lump.ni[v],invK);''')
 sub('   if(z<limit)j=s.pos[PREF[u*24+z]&65535];','''   if constexpr(group){
    if(t>=0){
     if(z<limit)j=s.pos[lump.out[u][z]];
     else i=s.pos[lump.in[v][z-limit]]+1;
    }
   }else if(z<limit)j=s.pos[PREF[u*24+z]&65535];''')
 sub('   if(i==j||i==j+1)continue;\n   int a=min(i,j),b=max(i,j);','''   if(i==j||i==j+1)continue;
   if constexpr(group)if(t<0&&(!lump.boundary(s,i)||!lump.boundary(s,j)||!lump.boundary(s,options[~t].k)))continue;
   int a=min(i,j),b=max(i,j);''')
 sub('    if(k==a||k==b)continue;\n    Move h;', '''    if constexpr(group)if(t>=0)k=lump.jump(s,i,j,gap,side);
    if(k==a||k==b)continue;
    Move h;''')
 sub('struct Survival{',source('contractwalk')+'\nstruct Survival{')
 sub('int saved=tide.at,changes=0;', 'int changes=0;')
 sub(' static Pivot dual;RNG pivotRng', ''' RNG coarseRng(rng.s^0x57cfff781ULL);
 static Pivot dual;RNG pivotRng''')
 sub('   if(soft&&frac>=archStart', '''   if(soft&&lump.mode&&frac>=(lump.mode&4096?.5:.11)&&frac<(lump.mode&8192?.745:.958)&&!(iters&(lump.mode&16384?4095:lump.mode&32768?65535:16383))){
    double groupStart=elapsed();
    int done=coarseWalk(s,win,coarseRng,invT,price,pressure);
    if(!(lump.mode&131072))accepted+=done;
    lump.spent+=elapsed()-groupStart;
   }
   if(soft&&frac>=archStart''')
 if mode is None:
  sub(' RNG coarseRng(', ' lump.mode=atoi(envs("STUDY","0"));RNG coarseRng(')
  sub('purse.reset();closeWindows();',r'''auto&lg=lump;
 fprintf(stderr,"coarse %ld %.7f %ld %ld %ld %ld %ld %ld %ld\n",iters,lg.spent,lg.attempts,lg.rounds,lg.steps,lg.taken,lg.levels,lg.checked,lg.earned);
 purse.reset();closeWindows();''')
 else:
  z=cut(z,' int mode=0;\n long attempts=', ' int heads[505]', f' static constexpr int mode={mode};\n')
  z=cut(z,' void verify(const State&s,const WindowPenalty&w){\n  ++checked;', ' bool propose(const State&s,Move&m,RNG&r){')
  z=z.replace('if(mode&65536)l.verify(s,w);','')
  for word in ['++rounds;','levels+=size;','++l.attempts;','++l.steps;','double prior=BEST_F;','l.earned+=BEST_F>prior+1.e-12;','l.taken+=changes;','double groupStart=elapsed();','lump.spent+=elapsed()-groupStart;']:
   sub(word,'')
  assert all(k not in z for k in ('abort();','STUDY','fprintf(stderr','verify(s,w)'))
 return z
def stats(tag):
 total=0
 for code in sorted(next(iter(read([tag]).values()))):
  if not code.startswith(n+':'):continue
  data=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+code+'.log')]
  total+=sum(r[7]for r in data)
  p=list(map(st.mean,zip(*data)))
  print(code,'%.1f M-step %.1f ms steps %.0f groups %.0f chains %.0f took %.0f length %.1f records %.1f'%(p[0]/1.e6,p[1]*1000,*p[2:6],p[6]/max(1,p[3]),p[8]))
 print('recomputed',int(total))
def proof():
 write(n,design());cc(n);tag='lkcontractproof'
 trial(tag,'balance29',1,[n+':'+str(65536+x)for x in [1,2,4,8,16,32,64,128,17024,2052]],.83,315216,include={1,2,3,4,5,6,8,9,10,11,13,14,16,17,19,20,22,23,24,25})
 stats(tag)
def panel():
 assert len(read(['lkcontractproof']))==20
 tag='lkcontract_a'
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,131072,16448,16512,16898,16960]
 test(tag,'balance29',0,[n+':'+str(x)for x in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk40','pathlk44','pathlk46','pathlk47']+[q for q in ('pathlk48','pathlk49','pathlk50') if (g/q).exists()],3.6,843384)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 from sixpace import use_recent
 run('validate_gate validate_scouts')
 use_recent()
 panel()
 run('likelihood scouts gate sampleepisodes heatstrip tradeoff')
