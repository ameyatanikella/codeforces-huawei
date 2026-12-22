"""Search across temporary dependency violations in a private state."""
from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 core=(d/'leeway.inc').read_text()
 if live:
  audit=r'''
 ll opened=0,saved=0,longer=0,relay=0,verified=0,kept=0,partial=0,steps=0;
 void check(const List&q){
  if(!(mode&4096))return;
  ++verified;
  int cnt=0,pen=0;
  for(int i=0;i<N;i++){
   int u=path.p[i];
   if(path.pos[u]!=i)abort();
   for(int v:succ[u])if(path.pos[v]<=i){
    int k=0;while(k<q.n&&(u!=q.u[k]||v!=q.v[k]))++k;
    if(k==q.n)abort();
    ++cnt;
   }
   int d=window.distance(u,i);
   if(d>8)abort();
   pen+=window.multiplier[u]*d;
  }
  ll g,e;fullGEi(path.p,g,e);
  if(g!=path.Gi||e!=path.Ei||fullCost(path.p)!=path.cost||path.cost>B||
     cnt!=q.n||pen!=window.total)abort();
 }
'''
  core=core.replace('AUDIT',audit).replace('OPEN','++opened;').replace('TRIAL','++steps;')
  core=core.replace('CHECK','if(!(opened&31))check(cur);').replace('NEXT','++partial;')
  sub(' propagateWindows();',' propagateWindows();leeway.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto &ls=leeway;
 fprintf(stderr,"leeway %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,ls.opened,ls.steps,ls.partial,ls.saved,ls.longer,ls.relay,ls.verified,ls.kept);
 purse.reset();closeWindows();''')
 else:
  core=core.replace('int mode=0;',f'static constexpr int mode={m};')
  for h in ['AUDIT','OPEN','CHECK','TRIAL','NEXT']:core=core.replace(h,'')
 for key in ['CHAIN','CLOSED']:
  qa='check(List{});++saved;longer+=step!=0;kept+=!window.total;'+('++relay;'if key=='CHAIN'else '') if live else ''
  core=core.replace(key,qa+'\n    swap(path,s);w=window;return true;')
 sub('static void anneal(',core+'\nstatic void anneal(')
 sub('''     accepted++;if(!win.total)offerBest(s);
    }
    continue;''','''     accepted++;if(!win.total)offerBest(s);
    }else if(!m.type&&leeway.walk(s,win,m,diff,d+coin-pressure*diff,fraction,price,pressure)){
     ++accepted;tide.record(s);if(!win.total)offerBest(s);
    }
    continue;''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 save('leeway',safe(make(dunlin())))
 z=make(dunlin(),1)
 assert 'abort();'not in z
 print(len(z))
