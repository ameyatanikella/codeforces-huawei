from workshop import *
def make(z,mode=None):
 live=mode is None
 def sub(a,r):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,r)
 tags=dict(OPTS='int mode=0; ll calls=0,tried=0,paths=0,adopted=0,verified=0,longer=0,depth=0;',CALL='calls++;',ATTEMPT='tried++;',CONNECT='paths++;',CHECK='(mode&32768)&&!(paths&7)',VERIFY='''if(test){
   if(slot!=l[n-1]||sum!=s.PO[l[n-1]])abort();
   auto p=s.p;copy(out+m.a,out+slot,p.begin()+m.a);
   int pg[505],bill=0;
   fill_n(pg,N,-1);
   for(int k=0;k<N;k++){
    if(pg[p[k]]!=-1)abort();
    pg[p[k]]=k;
    bill+=w.multiplier[p[k]]*w.distance(p[k],k);
   }
   for(int i=0;i<n;i++)if(pg[s.p[x[i]-1]]+1!=pg[s.p[x[(i+1)%n]]])abort();
   ll g,e;fullGEi(p,g,e);
   if(g!=s.Gi+dg||e!=s.Ei+de||fullCost(p)!=s.cost+crossed||bill!=w.total+change)abort();
   verified++;
  }''',SUCCESS='''adopted++;depth+=n;longer+=n>=5;
  if(mode&32768){
   for(int k=0;k<N;k++){
    int x=s.p[k];if(s.pos[x]!=k)abort();
    for(int v:succ[x])if(s.pos[v]<=k)abort();
   }
  }''')
 h=(d/'hitch.inc').read_text()
 for k,v in tags.items():
  assert h.count(k)==1,(k,h.count(k))
  h=h.replace(k,v if live else f'static constexpr int mode={mode};' if k=='OPTS' else 'false' if k=='CHECK' else '')
 if live:
  sub(' propagateWindows();',' propagateWindows();hitch.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''auto&x0=hitch;
 fprintf(stderr,"hitch %ld %ld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,x0.calls,x0.tried,x0.paths,x0.adopted,x0.verified,x0.longer,x0.depth);
 purse.reset();closeWindows();''')
 a='static void anneal(State&s,RNG&rng,'
 sub(a,h+'\n'+a)
 a='   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))'
 sub(a,'''   if(soft&&hitch.mode&&frac>(hitch.mode&512?.46:.07)&&frac<.97){
    int reps=hitch.mode&1024?8:hitch.mode&2048?1:3;
    for(int h=0;h<reps;h++)accepted+=hitch.go(s,win,pivotRng,price,pressure,invT);
   }
'''+a)
 return z
if __name__=='__main__':save('hitch',safe(make(dunlin())))
