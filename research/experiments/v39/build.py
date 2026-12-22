"""Population search treatments on the verified original v38. Launch from root."""
from pathlib import Path
from hashlib import sha256
import sys,re
d=Path(__file__).resolve().parent
src=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
assert sha256(src.encode()).hexdigest()=='30079fa28fd5a097f52b5d568264dc2f1328be4afb95aa302052d83a534f0079'
assert sha256(Path('versions/compact/v38_original.cpp').read_bytes()).hexdigest()=='6d471e3801c64ffaa93d9f4817dfa091b975314b5d6e508466fc39492cfd28e5'
out=Path('bin/v39_study')
out.mkdir(exist_ok=True)
sys.path.insert(0,str(d.parent/'v36'))
from packseq import solve
def rep(a,b):
    global s
    assert s.count(a)==1,a
    s=s.replace(a,b)
def population(params):
    dynamic='EXP' in params
    def cfg(t,v):
        if dynamic:return ('atoi' if t=='int' else 'atof')+'(envs("P_'+v.upper()+'","'+str(defaults[v])+'"))'
        return str(params.get(v,defaults[v]))
    defaults=dict(size=4,epoch=32768,start=.14,finish=.65,width=3.,niche=0)
    settings=''.join(t+' '+v+'='+cfg(t,v)+';\n ' for t,v in [('int','size'),('int','epoch'),('double','start'),('double','finish'),('double','width'),('int','niche')])
    if 'first' in params:settings=settings[:settings.index('int niche=')]
    body=(d/'population.inc').read_text().replace('CFG',settings)
    body=body.replace('   NICHE','''   if(niche){
    // Keep the best, then compare whole routes in the same link neighborhood.
    // Each time we copy a route we also protect a distinct alternative.
    int ids[K];iota(ids,ids+n,0);
    swap(ids[0],ids[pick]);
    for(int j=0;j+1<n;j+=2){
     int b=ids[j],q=j+1,low=N+1;
     for(int h=j+1;h<n;h++){
      int diff=0;
      auto&x=kids[b];auto&y=kids[ids[h]];
      for(int k=0;k<N;k++)diff+=x.at(k+1)!=y.at(y.pos[x.p[k]]+1);
      if(diff<low)low=diff,q=h;
     }
     swap(ids[j+1],ids[q]);
     int w=ids[j+1];
     int keep=f[b]>f[w]?b:w;
     pool[j]=kids[keep];
     pool[j+1]=kids[keep];
    }
    if(n&1)pool[n-1]=kids[ids[n-1]];
   }''' if (dynamic or params.get('niche')) and 'first' not in params else '')
    if 'first' in params:body=body.replace('\n\n   RECORD','\n   RECORD')
    body=body.replace('COUNTERS','int cycles=0,distinct=0;double eff=0,edges=0;' if dynamic else '')
    body=body.replace('RECORD','''++cycles;
   int unique=1;
   for(int t=1;t<n;t++){
    int k=0;while(k<t&&pool[k].p!=pool[t].p)++k;
    unique+=k==t;
    int change=0;
    for(int j=0;j<N;++j){
     int v=kids[t].p[j];
     change+=kids[t].at(j+1)!=kids[0].at(kids[0].pos[v]+1);
    }
    edges+=double(change)/(N*(n-1));
   }
   distinct+=unique;
   double sq=0;for(int i=0;i<slot;i++)sq+=mass[i]*mass[i];eff+=tot*tot/sq;''' if dynamic else '')
    rep('static void anneal(',body+'\nstatic void anneal(')
    rep(' double nextMerge=.625;', ' Colony pop;\n double nextMerge=.625;')
    rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&!(iters&(pop.epoch-1)))pop.switchAt(s,win,frac,price,pressure,1/invT,hist,high);''')
    if dynamic:
        rep(' closeWindows();\n offerBest(s);',r''' fprintf(stderr,"pop %d %d %.3f %.3f\n",pop.cycles,pop.distinct,pop.eff,pop.edges);
 closeWindows();
 offerBest(s);''')
def instrument():
    rep('static bool chainStep(', 'static long calls=0;\nstatic bool chainStep(')
    rep(' oldKey[depth]=',' ++calls;oldKey[depth]=')
    rep(' closeWindows();\n offerBest(s);',r''' fprintf(stderr,"stats %ld %ld %ld\n",calls,iters,accepted);
 closeWindows();
 offerBest(s);''')
def generate(arg):
    global s
    s=src
    name,*args=arg.split(':')
    opt=dict(z.split('=') if '=' in z else (z,True) for z in args)
    if 'guide' in opt:
        import guide
        guide.apply(rep,d,opt)
    if 'bridge' in opt:
        import bridge
        bridge.apply(rep,d,opt)
    if 'pop' in opt:population(opt)
    if 'EXP' in opt:instrument()
    if 'release' in opt:
        rep('Routing v38.', 'Routing v39.')
        (out/(name+'_readable.cpp')).write_text(s)
        s=solve(s,goal=64600)
        assert len(s.encode())+s.count('\n')<=65536
    (out/(name+'.cpp')).write_text(s)
if __name__=='__main__':
    for a in sys.argv[1:]:generate(a)
