from matched import compare as show_paired
from extensions import *
from balanced_clock import test
n='lkscouts'
def build(parent=None,mode=None):
 z=parent or extend(4)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('scouts')+'static void anneal(State&s')
 sub(' if(heat>.5&&N>=50)edgePrices(',''' bool fast=scouts.probe;
 if(scouts.mode){drift.at=0;drift.ema=-1;chronicle.slot=0;}
 if(!fast&&heat>.5&&N>=50)edgePrices(''')
 sub('  recent.count=recent.slot=0;', '  recent.count=recent.slot=0;scouts.enter();')
 sub(' relief.init();double adjustAt=.12;', ' if(scouts.mode)relief.base=0;relief.init();double adjustAt=fast?.215:.12;')
 sub(' double invT=1.0/T0,adj=0.0;', ''' if(fast&&!(scouts.mode&4096))T0=.208*scale,Tend=.025*scale;
 double invT=1.0/T0,adj=0.0;''')
 sub('tick=1+timeoutR+int(iters>>10);','tick=scouts.offset+1+timeoutR+int(iters>>10);')
 sub('if(soft&&frac>=reflect', 'if(!fast&&soft&&frac>=reflect')
 sub('    adjustAt=frac+.052;','    adjustAt=frac+(fast?.337:.052);')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','if(frac>=.12&&frac<.959){relief.update(s,frac);scouts.bias(frac,scal);}')
 sub('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)', '   if(!fast&&mainPass&&shortlist&&frac>=.08+memory0.seen*.15)')
 sub('   if(mainPass&&shortlist&&!(iters&16383))flow.observe', '   if(!fast&&mainPass&&shortlist&&!(iters&16383))flow.observe')
 sub('   if(mainPass&&shortlist){\n    if(!net.n', '   if(!fast&&mainPass&&shortlist){\n    if(!net.n')
 sub('   if(mainPass&&shortlist&&frac>=nextMerge','   if(!fast&&mainPass&&shortlist&&frac>=nextMerge')
 sub('purse.reset();closeWindows();', '''if(fast){scouts.offset=tick+16;scouts.tried+=iters;}
 purse.reset();closeWindows();''')
 sub('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','''   if(scouts.mode&&N>=50&&cur.cost<=B&&elapsed()<.42*TL){
    auto &study=scouts;
    int mode=study.mode;
    int n=mode&1?2:mode&2?7:mode&4?1:4;
    State keep=BEST;
    RNG sampler(rng.s^0x54181af97ULL);
    double left=elapsed();
    double span=(cutoff*TL-left)*(mode&8?.082:mode&16384?.32:mode&32768?.235:.161);
    study.probe=true;
    study.before=100.*exp(keep.F())/U;
    for(int z=1;z<=n;z++){
     State next=cur;
     BEST_F=-1.e50;offerBest(next);
     anneal(next,sampler,left+span*z/n,.7);
     study.save(BEST);
     if(BEST_F>keep.F())keep=BEST;
    }
    study.probe=false;study.time=elapsed()-left;
    BEST=keep;BEST_F=BEST.F();
    if(mode&2048)cur=keep;
   }
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);''')
 if mode is None:
  sub('   if(scouts.mode&&N>=50', '   scouts.mode=atoi(envs("STUDY","0"));\n   if(scouts.mode&&N>=50')
  sub('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);',r'''   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   fprintf(stderr,"scouts %ld %.7f %d %.10f %.10f %.10f\n",scouts.tried,scouts.time,scouts.number,scouts.before,scouts.pilot/max(1,scouts.number),100.*exp(BEST_F)/U);''')
 else:
  z=cut(z,'  if(mode&65536){\n   if(!validOrder(s.p)', '  for(int i=0;i<N;i++){\n   int u=s.p[i],v=s.at(i+1);\n   hist[u]')
  sub(' int mode=0,number=0,offset=0;',f' static constexpr int mode={mode};int number=0,offset=0;')
  for word in ['long tried=0;', 'double pilot=0,time=0,before=0;','pilot+=100.*exp(s.F())/U;','scouts.tried+=iters;','study.before=100.*exp(keep.F())/U;','study.time=elapsed()-left;']:sub(word)
  assert not any(k in z for k in ('abort();','STUDY','fprintf(stderr'))
 return z
def stats(tag):
 runs=0
 for code in sorted(next(iter(read([tag]).values()))):
  if not code.startswith(n+':'):continue
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+code+'.log')]
  total=list(map(st.mean,zip(*rows)));runs+=sum(x[2]for x in rows)
  print(code,'steps %.3fM time %.3f number %.1f start %.3f after %.3f gap %.3f'%(total[0]*1.e-6,*total[1:5],total[5]-total[4]))
 print('previews verified',int(runs))
def proof():
 write(n,build());cc(n)
 tag='lkscoutproof'
 trial(tag,'balance34',1,[n+':'+str(65536+i)for i in [1,2,4,8,1026,2050,4100,16416,33841]],.95,497213,include={1,2,3,4,5,7,8,10,11,13,14,16,17,18,20,22,23,25})
 stats(tag)
def pilot():
 assert len(read(['lkscoutproof']))==18
 tag='lkscout_a'
 modes=[0,1,2,4,8,10,16,17,18,32,34,64,128,256,512,1024,2048,4096,8192,16384,16386,32768,32770,33794,34818]
 test(tag,'balance34',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,34,36,40,44,46,47,48,49,50,51,52,53,54,55,56]if(g/('pathlk'+str(v))).exists()],3.6,573244)
 stats(tag);report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 from sequential import run
 run('bundle_recheck third_bundle screensecond validate_look')
 use_recent();pilot()
