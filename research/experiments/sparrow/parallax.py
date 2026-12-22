"""Separate orientation, placement information, and opportunity refresh."""
from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 old=z[z.index('static void mirror('):z.index('// Take a candidate arc and carry')]
 marker=' // Reconstruct the opportunity list in the new orientation.'
 core=old[old.index(marker):].strip()
 pre=old[:old.index(marker)].rstrip()+'\n}\n'
 i=core.index(' alternatives(s);makeCandidates()')
 cost=core[:i].replace('in the new orientation','for the current orientation')
 cost=cost.replace('const double local=.47,dis=.65,cost=.72;', 'const double local=mode&128?.89:mode&256?.26:.47,dis=.65,cost=.72;')
 cost=cost.replace('  weight[u][v]=sv(u,v)', '''  double val=sv(u,v)''').replace('+.55*abs(i-j)/N);','+.55*abs(i-j)/N);')
 cost=cost.replace('local*(fee+scal*.55*abs(i-j)/N);','''local*(fee+scal*.55*abs(i-j)/N);
  weight[u][v]=mode&512?.42*weight[u][v]+.58*val:val;''')
 guide=core[i:].strip()
 assert guide.startswith('alternatives(s);')and guide.endswith('}')
 guide=guide.replace('alternatives(s);','').rsplit('}',1)[0].rstrip()
 head='''
struct Parallax{
 int mode=0;
 double next=0;
 int prior[505],remain[505];
 double interval()const{return mode&4?.145:mode&8?.054:mode&16?.31:mode&32?.023:2.;}
 double first()const{return mode&1024?.025:mode&2048?.305:.133;}
 AUDIT
 void refit(const State&s,unsigned shortlist,bool update,bool flip){
  if(update){
COST
   alternatives(s);
  }
  GUIDED
  MEASURE
 }
} parallax;
'''.replace('COST',cost).replace('GUIDED',guide)
 watch='''++count;turns+=flip;reprice+=update;
  if(mode&32768){
   for(int u=0;u<N;u++){
    if(PREFN[u]<0||PREFN[u]>24)abort();
    for(int j=0;j<PREFN[u];j++){
     int v=PREF[u*24+j]&65535;
     if(v==u||v>=N||!canBeAdj(u,v)||!isfinite(weight[u][v]))abort();
     if(s.pos[u]+1==s.pos[v])matched++;
     ++pairs;
    }
   }
   ll g,e;fullGEi(s.p,g,e);if(g!=s.Gi||e!=s.Ei||fullCost(s.p)!=s.cost)abort();
  }'''
 if live:
  head=head.replace('AUDIT','ll count=0,turns=0,reprice=0,pairs=0,matched=0;').replace('MEASURE',watch)
  sub(' propagateWindows();',' propagateWindows();parallax.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto &ls=parallax;
 fprintf(stderr,"parallax %ld %ld %lld %lld %lld %lld %lld\\n",iters,accepted,ls.count,ls.turns,ls.reprice,ls.pairs,ls.matched);
 purse.reset();closeWindows();''')
 else:head=head.replace('AUDIT','').replace('MEASURE','').replace('int mode=0;',f'static constexpr int mode={m};')
 head=head.replace(' int prior[505],remain[505];','')
 sub(old,pre+head+'\n')
 sub(' double reflect=.385;', ''' auto &prx=parallax;
 double reflect=prx.mode&64?.201:.385;
 prx.next=prx.interval()<1.?prx.first():2.;''')
 sub('''   if(soft&&frac>=reflect&&frac<.956&&!(iters&16383)){
    reflect+=.25;adjustAt=frac;
    purse.reset();mirror(s,win,shortlist);chronicle.index();purse.fresh();
    high=-1e20;''','''   if(soft&&frac>=min(reflect,prx.next)&&frac<.956&&!(iters&16383)){
    bool due=frac>=reflect,flip=due&&!(prx.mode&2),extra=frac>=prx.next;
    if(due)reflect+=prx.mode&64?.116:.25;
    if(extra)prx.next=frac+prx.interval();
    bool refresh=(due&&!(prx.mode&1))||extra;
    if(flip||refresh){
     adjustAt=frac;purse.reset();
     if(flip)mirror(s,win,shortlist);
     prx.refit(s,shortlist,refresh,flip);chronicle.index();purse.fresh();
    }
    if(flip){
    high=-1e20;''')
 sub('    for(int k=0;k<min(tau,drift.at);k++)invert(drift.lag[k]);', '    for(int k=0;k<min(tau,drift.at);k++)invert(drift.lag[k]);\n    }')
 # Repricing directly at the first collection can replace the once-per-run
 # global reset of the candidate lists.
 sub('purse.reset();edgePrices(s.invQG);alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();purse.fresh();','''purse.reset();
     if(prx.mode&4096)prx.refit(s,shortlist,true,false);
     else{edgePrices(s.invQG);alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();}
     purse.fresh();''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':save('parallax',safe(make(dunlin())))
