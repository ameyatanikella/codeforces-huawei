from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 h=(d/'riprap.inc').read_text().replace('CONF','int mode=0;'if live else 'static constexpr int mode='+str(m)+';')
 val={'DIAG':'int epochs=0,swaps=0,fromStart=0,count=0;ll changed=0;double lifted=0.,real=0.;',
  'EPOCH':'++epochs;',
  'NOTE':'''++swaps;fromStart+=!pick;lifted+=loss;real+=(q[pick].F()-s.F())/z;
   for(int k=0;k<N;k++)changed+=s.at(s.pos[k]+1)!=q[pick].at(q[pick].pos[k]+1);''',
  'CHECK':'''if(mode&32768){
   ++count;
   State copy;copy.init(s.p);
   if(copy.pos!=s.pos||copy.PO!=s.PO||copy.PP!=s.PP||copy.cost!=s.cost||copy.Gi!=s.Gi||copy.Ei!=s.Ei||s.cost>B)abort();
   if(abs(peak-score(s,w,price,pressure))>1.e-11)abort();
   int test=0;
   for(int k=0;k<N;k++){
    int u=s.p[k];
    if(s.pos[u]!=k||w.distance(u,k)>8)abort();
    for(int v:succ[u])if(s.pos[v]<=k)abort();
    test+=w.multiplier[u]*w.distance(u,k);
    if(test!=w.prefix[k+1])abort();
   }
   if(test!=w.total)abort();
   }'''}
 for k,t in val.items():
  assert h.count(k)==1;h=h.replace(k,t.replace('abort();','{fprintf(stderr,"riprap diagnostic %d\\n",__LINE__);abort();}')if live else '')
 sub('static void anneal(',h+'\nstatic void anneal(')
 sub('    reflect+=.25;adjustAt=frac;', '    reflect+=.25;adjustAt=frac;riprap.used=riprap.repeat=0;')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&!(iters&8191)&&riprap.exchange(s,win,price,pressure,invT,frac,hist)){
    high=-1e20;
    if(!win.total)offerBest(s);
   }''')
 if live:
  sub(' propagateWindows();',' propagateWindows();riprap.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto &rr=riprap;
 fprintf(stderr,"riprap %ld %ld %d %d %d %d %lld %.7f %.7f\\n",iters,accepted,rr.epochs,rr.swaps,rr.fromStart,rr.count,rr.changed,rr.lifted,rr.real);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 assert 'abort'not in make(dunlin(),5)
 save('riprap',safe(make(dunlin())))
