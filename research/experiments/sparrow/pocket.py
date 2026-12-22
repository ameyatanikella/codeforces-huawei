"""Variable size block ejection. Every non-internal edge is charged once."""
from workshop import *
opts=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,2080,3072,2176,6160,6144,10240]
tests={
'AUDIT_FIELDS':'''long long calls=0,tried=0,partial=0,checked=0,done=0,deep=0,changed=0,dep2=0;
 double gained=0.;''',
'ROOT':'''++calls;bool shift=false;''',
'CHECK_PARTIAL':'''if(dep)++partial;
   if(mode&32768){
    vector<int> route(seq,seq+N);State y;y.init(route);++checked;
    if(y.cost!=s.cost+carried.dC)abort();
    int l=seq[h-1],r=seq[h];
    if(y.Gi-int(sr(l,r)&131071)!=s.Gi+carried.dGi||y.Ei-int(sr(l,r)>>17)!=s.Ei+carried.dEi)abort();
    for(int j=0;j<N;++j){
     int t=seq[j];if(y.pos[t]!=j)abort();
     if(j>=h)for(int x:pred[t])if(pos[x]>=j-h)abort();
    }
    if(H!=y.PO[h]||P!=y.PP[h])abort();
   }''',
'PROBE':'''++tried;
     if((mode&32768)&&!(tried%401)){
      vector<int> route;
      route.insert(route.end(),seq+k,seq+k+g);
      route.insert(route.end(),seq+h,seq+k);
      route.insert(route.end(),seq,seq+h);
      route.insert(route.end(),seq+k+g,seq+N);
      State y;y.init(route);++checked;
      if(y.cost!=s.cost+m.dC)abort();
      unsigned cut=g?sr(route[g-1],route[g]):0;
      if(y.Gi-(cut&131071)!=s.Gi+m.dGi||y.Ei-(cut>>17)!=s.Ei+m.dEi)abort();
      int bill=0;
      for(int f=g;f<N;f++){
       int x=route[f];
       if(y.pos[x]!=f)abort();
       for(int p:pred[x])if(y.pos[p]>f)abort();
       if(!g&&!w.freeAll)bill+=dist(w,x,f);
      }
      if(!g&&bill!=cost)abort();
     }''',
'CHECK_ANSWER':'''if(mode&32768){
       vector<int> route(ans,ans+N);State y;y.init(route);++checked;
       if(y.cost!=s.cost+m.dC||y.Gi!=s.Gi+m.dGi||y.Ei!=s.Ei+m.dEi)abort();
       int bill=0;
       for(int f=0;f<N;f++){
        int x=ans[f];
        if(y.pos[x]!=f)abort();
        for(int u:pred[x])if(y.pos[u]>f)abort();
        if(!w.freeAll)bill+=dist(w,x,f);
       }
       if(bill!=cost)abort();
      }''',
'ACCEPT':'''++done;deep+=winner>0;dep2+=winner>1;changed+=winner>0&&shift;
  gained+=deltaF(s,out,1,1.);''',
'CHECK_RESULT':'''if(mode&32768){
   State y;y.init(s.p);++checked;
   if(y.pos!=s.pos||y.cost!=s.cost||s.cost>B||y.PP!=s.PP||y.PO!=s.PO||y.Gi!=s.Gi||y.Ei!=s.Ei)abort();
   if(!w.freeAll){
    WindowPenalty z=w;z.init(y);int total=0;
    for(int k=0;k<N;k++){if(z.D[k]!=w.D[k])abort();total+=z.D[k];}
    if(total!=w.total)abort();
   }
  }'''
}
def make(z,m=None):
 live=m is None
 def sub(a,g):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,g)
 h=(d/'pocket.inc').read_text()
 h=h.replace('CONFIG','int mode=0;'if live else 'static constexpr int mode='+str(m)+';')
 for a,b0 in tests.items():assert h.count(a)==1;h=h.replace(a,b0 if live else'')
 if live:
  h=h.replace('carried=take;','shift|=h!=amount;carried=take;')
  sub('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){','static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){\n pocket.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"pocket %lld %lld %lld %lld %lld %lld %lld %lld %.8f %.6f\\n",pocket.calls,pocket.tried,pocket.partial,pocket.checked,pocket.done,pocket.deep,pocket.dep2,pocket.changed,pocket.gained,pocket.used);
 purse.reset();closeWindows();''')
 a='static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){'
 sub(a,'\n'+h+'\n'+a)
 # The regular proposals go on with the same PRNG stream.
 a='   if(soft&&frac>=archStart'
 sub(a,'   if(soft&&!(iters&2047))accepted+=pocket.drive(s,win,invT,price,pressure,frac,deadline);\n'+a)
 return z
if __name__=='__main__':save('pocket',safe(make(dunlin())))
