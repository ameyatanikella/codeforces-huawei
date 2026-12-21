"""Use the real operations under a fixed control clock to test trajectory identity."""
from pathlib import Path
from builder import base
import sys
regular=Path("audit36.cpp").read_text()
for name in sys.argv[1:]:
    copy=regular
    source=(base/(name+'.cpp')).read_text()
    if 'vector<uint64_t> bill;' in source:
        copy=copy.replace('x.PP==a.PP&&x.PO==a.PO','x.bill==a.bill')
        copy=copy.replace(' int p=0;\n for(int i=0;i<N;i++){\n  int u=a.p[i]', ''' ll oo=0,pp=0;
 for(int i=0;i<=N;i++){
  assert(a.PO(i)==oo&&a.PP(i)==pp);
  if(i<N){oo+=O[a.p[i]];pp+=PIN[a.p[i]];}
 }
 int p=0;
 for(int i=0;i<N;i++){
  int u=a.p[i]''')
    # Use the original rollback tests and the real annealing walk on separate trials.
    # Band, trellis and exact output are audited on the chosen build separately.
    first=copy[:copy.index('static void inspectSmall()')]
    last=copy[copy.index('static bool precedence('):copy.index('static void inspectBand(')]
    last+=copy[copy.index('static void inspectLarge()'):copy.index('int main(){',copy.index('static void inspectLarge()'))]
    if 'inspectBand(' in last:last=last.replace('for(int i=0;i<31;i++)inspectBand(base);','').split('#ifndef USE_DRIVER')[0]
    assert 'inspectBand' not in last
    intro=first+last
    source=source.replace('static void anneal(State&s,RNG&rng,double deadline', '''static void assertState(const State&,const WindowPenalty&);
static uint64_t fingerprint=0;
static void anneal(State&s,RNG&rng,double deadline''')
    begin=source.index('static void anneal(');end=source.index('struct Band{',begin)
    body=source[begin:end]
    assert body.count('double start=elapsed()')==1 and body.count('double t=elapsed()')==1
    body=body.replace('double start=elapsed()','double start=0.').replace('double t=elapsed()', '''if(soft)assertState(s,win);
   auto take=[&](uint64_t x){fingerprint=(fingerprint^x)*1099511628211ull;};
   take(rng.s);take(s.cost);take(s.Gi);take(s.Ei);take(accepted);take(win.total);
   for(int u:s.p)take(u+1);
   double t=double(iters)/196608''')
    source=source[:begin]+body+source[end:]
    main='''int main(int argc,char**argv){
 T_START=chrono::steady_clock::now();
 if(argc<2){inspectLarge();return 0;}
 int i=atoi(argv[1]);randomBits.s+=i*631147ull;
 int n=i%3==0?500:i%3==1?237:82;
 State s=generateCase(n,i,false);
 RNG rand(984729+i*81);
 anneal(s,rand,1.);
 assert(validOrder(BEST.p));
 printf("%d %llu %lld %lld %lld %lld %lld %lld\\n",i,(unsigned long long)fingerprint,s.cost,s.Gi,s.Ei,cc,ci,hit);
 return 0;
}
'''
    target=base/('record_'+name+'.cpp')
    target.write_text(intro.replace('#include SOLVER',source)+main)
