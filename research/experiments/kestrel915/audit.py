from build import *
# Instrument accepted states, including soft-window and mirrored walks.
def audit(name):
 z=Path('research/sources/former_names/solver_'+name+'.cpp').read_text()
 z=change(z,'   tick=1+timeoutR+int(iters>>10);','''   if(shortlist&&iters&&(iters&2047)==0){
    ll g0,r0;fullGEi(s.p,g0,r0);
    if(s.cost!=fullCost(s.p)||s.Gi!=g0||s.Ei!=r0)abort();
    int dist=0;ll sx=0,sy=0;
    for(int i=0;i<N;i++){
     int u=s.p[i];if(u<0||u>=N||s.pos[u]!=i)abort();
     if(s.PO[i]!=sx||s.PP[i]!=sy)abort();
     sx+=O[u];sy+=PIN[u];
     for(int v:succ[u])if(s.pos[v]<=i)abort();
     if(soft){
      dist+=win.multiplier[u]*win.distance(u,i);
      if(win.total&&win.prefix[i+1]!=dist)abort();
     }
    }
    if(soft&&dist!=win.total)abort();
    if(!BEST.p.empty()&&(!validOrder(BEST.p)||fullCost(BEST.p)>B))abort();
    auditIterations++;
   }
   tick=1+timeoutR+int(iters>>10);''')
 z=change(z,'static int N;', 'static int N,auditIterations;').replace(' fputs(buf.c_str(),stdout);',' fprintf(stderr,"%d",auditIterations);fputs(buf.c_str(),stdout);')
 build(name+'_audit',z)
 count=0
 inputs=sorted(Path('bin/sparrow/lagoon').glob('p*_s00*.in'))[::4]+sorted(Path('bin/sparrow/mesa').glob('p*_s00*.in'))[::4]+sorted(Path('research/tests/tests').glob('*_500.in'))
 for p in inputs:
  with p.open() as inp,(b/'audit.out').open('w')as out:
   ans=sp.run([b/(name+'_audit')],env=dict(os.environ,ROUTE_TL='.47'),stdin=inp,stdout=out,stderr=sp.PIPE)
   assert ans.returncode==0,(name,p,ans.stderr[:200])
   count+=int(ans.stderr)
  sp.check_output(['bin/scorer',p,b/'audit.out'])
 with (d/'audit.tsv').open('a')as f:print(name,len(inputs),count,file=f,sep='\t')
 print(name,len(inputs),count,flush=True)
for name in sys.argv[1:]:audit(name)
