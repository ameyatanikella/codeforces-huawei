"""Path search over adjacent sequences of separated exchanges. Test the
extra neighborhood at several stages, sharing exact DAG and cost checks."""
from workshop import *
def combine(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 core=(d/'crossbar.inc').read_text()
 fields=['COUNTS','VISIT','BEFORE','CHOSEN','AUDIT','END']
 if live:
  bits=['ll visits=0,calls=0,updates=0,won=0,checks=0,adj=0,wide=0,nodes=0;double gain=0;',
   '++visits;',
   'double estimate=g[N][z].sum,top=BEST_F;int broad=0,runs=0,neighbors=0,prior=N+1;',
   'broad+=i<j;runs++;neighbors+=r==prior;prior=a;',
   '''if(mode&4096){
    vector<int> seen(N);
    for(int x:answer)if(seen[x]++)abort();
    ll f,e;fullGEi(answer,f,e);
    double exact=(f-s.Gi)*slope-(e-s.Ei)*.000002-price*(fullCost(answer)-s.cost)*INV_B;
    if(!hard){
     exact-=pressure*(have-w.total);
     if(relief.strength&&!(mode&128))for(int i=1;i<N;i++)
      exact+=relief.rebate[answer[i-1]][answer[i]]-relief.rebate[s.p[i-1]][s.p[i]];
    }
    if(!noise&&fabs(exact-estimate)>1.e-8){
     fprintf(stderr,"bad shift %.13f %.13f\\n",exact,estimate);abort();
    }
    ++checks;
   }''',
   'updates++;nodes+=runs;wide+=broad;adj+=neighbors;won+=BEST_F>top;gain+=100*(exp(BEST_F)-exp(top))/U;']
  sub(' propagateWindows();',' propagateWindows();crossbar.mode=atoi(envs("MODE","0"));')
  sub(' const vector<int>&out=', ''' auto &cb=crossbar;
 fprintf(stderr,"crossbar %lld %lld %lld %lld %lld %lld %lld %lld %.9f %.9f\\n",cb.calls,cb.visits,cb.updates,cb.won,cb.checks,cb.adj,cb.wide,cb.nodes,cb.gain,cb.spent);
 const vector<int>&out=''')
 else:
  core=core.replace('int mode=0;',f'static constexpr int mode={m};')
  bits=['']*6
 for k,v in zip(fields,bits):core=core.replace(k,v)
 sub('static void anneal(',core+'\nstatic void anneal(')
 if live or m&1:
  sub('   if(soft&&frac>=archStart', '''   if(soft&&(crossbar.mode&1)&&frac>=crossbar.due&&frac<.982&&crossbar.spent<(crossbar.mode&256?.12:.055)/invDur){
    auto &cb=crossbar;int k=cb.mode;
    cb.due=frac+(k&256?.027:.073);
    double clock0=elapsed();
    TRACE
    if(cb.sweep(s,win,k&32?56:k&16?15:30,k&64?4:2,invT,price,pressure,deadline,false)){++accepted;tide.record(s);}
    cb.spent+=elapsed()-clock0;
   }
   if(soft&&frac>=archStart'''.replace('TRACE','++cb.calls;'if live else ''))
 if live or m&8:
  sub('    buildNetEdges();','''    if((crossbar.mode&8)&&elapsed()<TL*.96){
     auto &cb=crossbar;
     WindowPenalty tmp{};
     double t=elapsed();
     TRACE
     cb.sweep(cur,tmp,cb.mode&16?27:61,4,1.,1.,0.,TL*.965,true);
     cb.spent+=elapsed()-t;
    }
    buildNetEdges();'''.replace('TRACE','++cb.calls;' if live else ''))
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 save('crossbar',safe(combine(dunlin())))
 for m in [1,3,8,11,65]:
  h=combine(dunlin(),m)
  assert 'abort();'not in h
  print(m,len(h))
