from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t,ct=1):
  nonlocal z
  assert z.count(a)==ct,(a,z.count(a));z=z.replace(a,t)
 code=(d/'terrace.inc').read_text()
 code=code.replace(' int mode=0;', ' int mode=0;' if live else f' static constexpr int mode={m};')
 code=code.replace('DIAG','ll total=0,good=0,checked=0,special=0;' if live else '')
 code=code.replace('  for(int x=1;x<=2;x++){','''  strict=mode&4;
  if(strict)for(int i=0;i<N;i++)if(WindowPenalty::distance(s.p[i],i))strict=false;
  for(int x=1;x<=2;x++){''').replace('    if(mode&4){','    if(strict){').replace(' int lp[505]', ' bool strict=false;\n int lp[505]')
 code=code.replace('   if(y<-100.)continue;','   if(y<-100.)continue;')
 check='''  ++total;good+=arg>=0;special+=arg>=0&&abs(i-arg)>1&&abs(j-arg)>1;
  if((mode&32768)&&((total*7+3)%40013==59||total==1)){
   vector<int> q;for(int a:s.p)if(a!=u&&a!=v)q.push_back(a);
   ll hit=INF;
   for(int c=0;c<N-1;c++){
    if(c<lo[u]||c>hi[u]||c+1<lo[v]||c+1>hi[v])continue;
    vector<int> r=q;r.insert(r.begin()+c,{u,v});
    bool ok=true;int where[505];
    for(int k=0;k<N;k++){
     where[r[k]]=k;if(strict&&WindowPenalty::distance(r[k],k))ok=false;
    }
    for(int a:{u,v}){
     for(int p:pred[a])if(where[p]>=where[a])ok=false;
     for(int p:succ[a])if(where[p]<=where[a])ok=false;
    }
    if(ok){
     ll exact=fullCost(r)-s.cost;
     if(c==arg&&best!=exact)abort();
     hit=min(hit,exact);
    }else if(c==arg)abort();
   }
   ++checked;if(hit!=best)abort();
  }'''
 code=code.replace('AUDIT',check if live else '')
 sub('static void mirror(',code+'\nstatic void mirror(')
 if live:
  sub(' propagateWindows();',' propagateWindows();terrace.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto&ts=terrace;
 fprintf(stderr,"terrace %ld %ld %lld %lld %lld %lld\\n",iters,accepted,ts.total,ts.good,ts.checked,ts.special);
 purse.reset();closeWindows();''')
 sub(' alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();',' terrace.fit(s);alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();')
 sub('purse.reset();edgePrices(s.invQG);alternatives(s);','purse.reset();edgePrices(s.invQG);if(!(terrace.mode&256))terrace.fit(s);alternatives(s);')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':save('terrace',safe(make(dunlin())))
