"""Make an experimental or frozen main-search build from original v38."""
from pathlib import Path
from hashlib import sha256
import sys
d=Path(__file__).resolve().parent
src=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
assert sha256(src.encode()).hexdigest()=='30079fa28fd5a097f52b5d568264dc2f1328be4afb95aa302052d83a534f0079'
assert sha256(Path('versions/compact/v38_original.cpp').read_bytes()).hexdigest()=='6d471e3801c64ffaa93d9f4817dfa091b975314b5d6e508466fc39492cfd28e5'
out=Path('bin/v41_study')
out.mkdir(exist_ok=True)
sys.path.insert(0,str(d.parent/'v36'))
from packseq import solve
def generate(arm):
    name,*options=arm.split(':')
    opts=dict(w.split('=',1) if '=' in w else (w,True) for w in options)
    s=src
    def rep(a,b):
        nonlocal s
        assert s.count(a)==1,a
        s=s.replace(a,b)
    dyn='exp' in opts
    def cfg(k,x):
        tp='int' if type(x)==int else 'double'
        val=('atoi' if tp=='int' else 'atof')+'(envs("W_'+k.upper()+'","'+str(x)+'"))' if dyn else opts.get(k,str(x))
        return f'{tp} {k}={val};'
    settings='\n '.join(cfg(k,x) for k,x in dict(width=112,count=3,every=8192,length=4,linked=5,noise=.42,start=.24).items())
    body=(d/'weave.inc').read_text().replace('CFG',settings)
    if 'queues' in opts:
        config=dict(width=144,count=12,every=65536,length=5,noise=.36,start=.24,credit=1.,fuzz=.23)
        assert opts.keys() <= config.keys()|{'queues','exp'}
        period=int(opts.get('every',config['every']))
        assert period>=256 and period&(period-1)==0
        body=body.replace(settings,'\n '.join(cfg(k,x) for k,x in config.items()))
        k=30 if dyn else int(opts.get('count',12))
        assert 2<=k<=30
        body='// Separate selected runs into two ordered queues. All other agents form a third.\n'+body[body.index('struct Weave'):]
        body=body.replace('K=5,S=1<<K',f'K={k},W=(K+1)/2+1,S=W*W').replace('dp[S][505][K+1]','dp[S][505][3]')
        body=body.replace('int end=1<<k,span[S]={};','int span[S];').replace('ll tokens[S]={};','ll tokens[S];')
        body=body[:body.index('  for(int m=0;m<end;m++)')]+(d/'grid.inc').read_text()+body[body.index('  OBSERVE'):]
        body=body[:body.index('  int l=clamp(x-r.range(width)')]+(d/'queues.inc').read_text()
    if 'focus' in opts:
        body=body.replace(' int width=', ' '+cfg('focus',1)+'\n int width=')
        body=body.replace('  // Start at an expensive', (d/'focus.inc').read_text()+'  // Start at an expensive')
    if 'request' in opts:
        body=body.replace(' int width=', ' int tail=-1,head=-1;'+cfg('request',0.)+'\n int width=')
        body=body.replace('   int left=min(x+1,y)', '''   tail=u;head=s.p[y];
   int left=min(x+1,y)''')
        body=body.replace('   return (q&524287)', '''   // This preference is used to pick a proposal only.
   double reward=request>=0?(u==tail&&v==head?request:0.):(u==tail&&v==s.at(s.pos[u]+1)?request:0.);
   return reward/invT+(q&524287)''')
    if 'law' in opts:
        rep(' for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);',''' double shape='''+('atof(envs("W_SHAPE","0"))' if dyn else opts['law'])+''';
 double ref=0,total=0;
 for(int i=0;i<4096;i++){
  double x=-log((i+.5)/4096.);
  ref+=x;total+=coins[i]=shape?expm1(shape*x)/shape:x;
 }
 for(double &x:coins)x*=ref/total;''')
    body=body.replace('COUNTERS','long asked=0,changed=0,taken=0,better=0,links=0;' if dyn else '')
    body=body.replace('OBSERVE','++asked;changed+=p!=s.p;' if dyn else '')
    body=body.replace('RECORD','''++taken;better+=gain>0;
  for(int i=0;i<N;++i)links+=s.at(i+1)!=z.at(z.pos[s.p[i]]+1);''' if dyn else '')
    if not dyn:
        body='\n'.join(line.rstrip() for line in body.splitlines() if line.strip())+'\n'
    rep('static void anneal(',body+'\nstatic void anneal(')
    rep(' double nextMerge=.625;', ''' static Weave mix;
 RNG wr(rng.s^0x6742fd13ULL);
 double nextMerge=.625;''')
    rep('   if(soft&&dual.mode','''   if(soft&&frac>=mix.start&&frac<stopsoft&&!(iters&(mix.every-1))
       &&mix.drive(s,win,wr,invT,price,pressure,deadline))++accepted;
   if(soft&&dual.mode''')
    if dyn:
        rep('static bool chainStep(', 'static long calls=0;\nstatic bool chainStep(')
        rep(' oldKey[depth]=',' ++calls;oldKey[depth]=')
        rep(' closeWindows();\n offerBest(s);',r''' fprintf(stderr,"stats %ld %ld %ld\nweave %ld %ld %ld %ld %ld\n",calls,iters,accepted,mix.asked,mix.changed,mix.taken,mix.better,mix.links);
 closeWindows();
 offerBest(s);''')
    else:
        rep('Routing v38.', 'Routing v41.')
        (out/(name+'_readable.cpp')).write_text(s)
        s=solve(s,goal=64600)
        assert len(s.encode())+s.count('\n')<=65536
    (out/(name+'.cpp')).write_text(s)
if __name__=='__main__':
    for arm in sys.argv[1:]:generate(arm)

