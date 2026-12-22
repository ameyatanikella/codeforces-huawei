"""Attempt the two unsupported cycles in one connected operation."""
from workshop import *
import itertools
def paths():
 # Enumerate every relative order including the dummy vertex.
 tested=0
 for n in range(5,16):
  for cuts in itertools.combinations(range(n),5):
   for start in range(5):
    c=cuts[start:]+cuts[:start]
    assert (c[2]-c[0])%n+(c[4]-c[2])%n<n
    ways=set()
    for link in [(1,3,0,4,2),(3,4,0,1,2)]:
     p=list(range(min(c)))
     a=c.index(min(c))
     arcs=[]
     for k in range(5):
      f=link[a];arcs.append((c[a],c[f]))
      if k==4:
       assert c[f]==max(c)
       break
      a=(f+1)%5;assert c[f]<c[a]
      p.extend(range(c[f],c[a]))
     p.extend(range(max(c),n-1))
     assert sorted(p)==list(range(n-1))
     d=[n-1]+p+[n-1]
     assert all(d[d.index((i-1)%n)+1]==j for i,j in arcs)
     assert (c[2],c[0])in arcs and (c[4],c[2])in arcs
     ways.add(tuple(p));tested+=1
    assert len(ways)==2
 print(tested,'connected tours and both prescribed links confirmed')
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 h=(d/'pentad.inc').read_text()
 h=h.replace('CONF','int mode=0;'if live else 'static constexpr int mode='+str(m)+';')
 hd={'COUNTERS':'long long tried=0,legal=0,n=0,checks=0,passed=0,alt=0;',
 'TRY':'++tried;','LIVE':'++legal;','CHECK':'++n;',
 'AUDIT':'''if((mode&32768)&&!(n&127)){
     vector<int> path=s.p;int pos=m.a;
     ll debt=0;
     for(int b=0;b<4;b++){
      if(u[b]>=v[b]||v[b]>N||u[b]<0)abort();
      for(int f=u[b];f<v[b];f++)path[pos++]=s.p[f];
     }
     if(pos!=m.c+1)abort();
     vector<int> seen(N,0);
     State temp;temp.init(path);
     for(int b=0;b<N;b++){
      if(seen[path[b]]++)abort();
      if(!w.freeAll)debt+=w.distance(path[b],b)*w.multiplier[path[b]];
     }
     if(temp.cost!=s.cost+m.dC||temp.Gi!=s.Gi+m.dGi||temp.Ei!=s.Ei+m.dEi)abort();
     if(temp.at(temp.pos[s.p[g-1]]+1)!=s.p[j]||temp.at(temp.pos[s.p[i-1]]+1)!=s.p[g])abort();
     auto all=[](int d){return false;};
     int probe=diff;pos=m.a;
     bool ok=true,wild=false;
     if(!w.freeAll)for(int f=0;f<4;f++){
      if(!w.run(u[f],v[f]-1,pos-u[f],probe,all))ok=false;
      pos+=v[f]-u[f];
     }
     if(!w.freeAll)for(int b=0;b<N;b++)wild|=w.distance(path[b],b)>8;
     if(wild==ok||(ok&&w.total+probe!=debt))abort();
     ++checks;
    }''',
 'COMPLETE':'''++passed;alt+=h;
    if(mode&32768){
     State tmp;tmp.init(s.p);int bill=0;
     if(tmp.cost!=s.cost||s.Gi!=tmp.Gi||tmp.Ei!=s.Ei||tmp.pos!=s.pos||s.PP!=tmp.PP||s.PO!=tmp.PO)abort();
     for(int k=0;k<N;k++){
      if(!w.freeAll)bill+=w.distance(s.p[k],k)*w.multiplier[s.p[k]];
      if(w.total&&w.prefix[k+1]!=bill)abort();
      for(int v:succ[s.p[k]])if(k>=tmp.pos[v])abort();
     }
     if(w.total!=bill||s.cost>B)abort();
    }'''}
 for a,b0 in hd.items():
  assert h.count(a)==1,a
  h=h.replace(a,b0.replace('abort();',r'{fprintf(stderr,"pentad failure line %d\n",__LINE__);abort();}') if live else '')
 sub('static bool retried;',h+'static bool retried;')
 if live or (m&1 and not m&4):
  sub('   if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g)send(g,j,i);','''   if((p||q)&&a!=-1&&b!=-1&&i!=g+1&&j+1!=g){
    int last=m;send(g,j,i);
    if(m==last&&i!=j)dest[63]={i,j,0};
   }''')
  sub('options[64];int tc=chronicle.moves','options[64];options[63]={0,0,0};int tc=chronicle.moves')
 if live or not m&4:
  idx='options[63].j,options[63].i'if live or m&1 else '0,0'
  trial='  if(!(pentad.mode&4)&&(pentad.mode&3)&&(!(pentad.mode&32)||!more.b)&&pentad.choose(s,w,g,room,price,pressure,depth,'+idx+'))return true;\n'
  if live:
   for place,x in [('  if(more.b){\n   Reply::Trial way=reply.record(s,more,g);','(pentad.mode&64)'),(' }\n Move inv;inv.a=m.a;','!(pentad.mode&64)')]:
    sub(place,trial.replace('if(!','if('+x+'&&!')+place)
  else:
   place='  if(more.b){\n   Reply::Trial way=reply.record(s,more,g);'if m&64 else ' }\n Move inv;inv.a=m.a;'
   sub(place,trial+place)
 if live or m&4:
  a='   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))'
  sub(a,'''   if(soft&&(pentad.mode&4)&&frac>.21&&chronicle.active&&recent.count>=4){
    auto&r=pentad.roll;
    for(int k=0;k<((pentad.mode&256)?12:4);k++){
     int g=BADN&&r.range(2)?1+s.pos[BADA[r.range(BADN)]]:1+r.range(N-1);
     if(g>=N)continue;
     int t=r.range(recent.count);
     int a=chronicle.parent[s.p[g]][t],b=recent.next[s.p[g-1]][t];
     double e=coins[r.next()&4095]/invT;
     if(pentad.choose(s,win,g,e,price,pressure,prevDepth+1,b<0?0:s.pos[b],a<0||b<0?0:s.pos[a]+1)){
      tide.record(s);++accepted;if(!win.total)offerBest(s);
     }
    }
   }
'''+a)
 if live:
  sub(' propagateWindows();',' propagateWindows();pentad.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto &pt=pentad;
 fprintf(stderr,"pentad %ld %ld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,pt.tried,pt.legal,pt.n,pt.checks,pt.passed,pt.alt);
 purse.reset();closeWindows();''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 paths()
 for m in [1,3,5,27,6,31,91,130]:
  src=make(dunlin(),m)
  assert 'pentad.mode=atoi'not in src
 save('pentad',safe(make(dunlin())))
