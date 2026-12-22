from swing import *
def solver(plan=None,fast=False):
 live=plan is None
 t=source('coupled').replace('CONFIG','int plan=0;'if live else f'static constexpr int plan={plan};')
 t=t.replace('AUDIT','''if(plan&65536){
      double calc=y.F()-s.F()-(price-1)*(y.cost-s.cost)*INV_B;int losses=0;
      for(int k=0;k<N;k++){
       int u=y.p[k];int dist=w.distance(u,k);
       if(dist>8)abort();
       losses+=dist*w.multiplier[u];
       for(int v:pred[u])if(y.pos[v]>=k)abort();
       if(k&&c.rebated&&relief.strength)calc+=relief.rebate[y.p[k-1]][u]-relief.rebate[s.p[k-1]][s.p[k]];
      }
      if(abs(expected-calc+pressure*(losses-w.total))>2.e-9||expected<=-coin)abort();
     }'''if live else '')
 z=source('cover')+swing()
 z=z[:z.index(' int improve(')]+t
 z=z[:z.index(' bool commit(')]+z[z.index(' double kick='):]
 def sub(a,b,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a))
  z=z.replace(a,b)
 sub(' const State*s;',''' const State*s;
 const WindowPenalty*win;
 int debt;
 bool rebated;
 double mult,stress,reward;''')
 sub('  gain=risk=0;change=0;', '  gain=risk=0;change=0;reward=0;')
 sub('  to[a]=j;to[b]=i;', '''  if(rebated&&relief.strength){
   const auto&w=relief.rebate;
   reward+=(double(w[u][y])+w[v][x])-(double(w[u][x])+w[v][y]);
  }
  to[a]=j;to[b]=i;''')
 sub('  ll bytes=0,dc=0;int time=0,x=0;', '  ll bytes=0,dc=0;int time=0,x=0;debt=-win->total;')
 sub('   if(shift<max(a.early,b.early)||shift>min(a.late,b.late))return 2;', '''   if(shift<max(a.early,b.early)||shift>min(a.late,b.late)){
    for(int j=i;j<e;j++){
     int v=s->p[j],d=win->distance(v,j+shift);
     if(d>8)return 2;
     debt+=win->multiplier[v]*d;
    }
   }''')
 sub('  return logq((s->Gi+gain)*.001)-logq(s->G)-risk*.000002-change*INV_B;', '  return dlogqFast(s->G,s->invQG,.001*gain)-risk*.000002-change*INV_B*mult-debt*stress+reward;')
 sub('      double gain=raw()-c.change*INV_B/q.unit;','      double gain=raw()+(c.reward-c.change*INV_B*c.mult-c.debt*c.stress)/q.unit;')
 z=base().replace('static void anneal(State&s',z+'\nstatic void anneal(State&s')
 a=' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);'
 sub(a,a+'''RNG grow(rng.s^0xc0371793ULL);
 '''+('routing.plan=atoi(envs("STUDY","0"));'if live else ''))
 a='   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))'
 sub(a,'''   if(soft&&!(iters&8191)){
    START
    accepted+=routing.active(s,win,grow,frac,invT,price,pressure,deadline);
    FINISH
   }
'''.replace('START','double when=elapsed();'if live else '').replace('FINISH','routing.charged+=elapsed()-when;'if live else '')+a)
 if live:
  sub('purse.reset();closeWindows();','''auto&t=routing.stats;
 fprintf(stderr,"coupled %ld %ld %.6f %d %d %lld %lld %lld %lld %lld %d %d %d %d %d\\n",iters,accepted,routing.charged,routing.episodes,routing.passed,t.starts,t.steps,t.closed,t.multi,t.legal,t.wins[0],t.wins[1],t.wins[2],t.wins[3],t.longest);
 purse.reset();closeWindows();''')
 return z
def counts(tag,prefix):
 d=read([tag])
 for n in sorted(next(iter(d.values()))):
  if not n.startswith(prefix+':'):continue
  a=[list(map(float,next(x for x in (g/t/(c+'_'+n+'.log')).read_text().splitlines()if x.startswith('coupled ')).split()[1:]))for t,c in d]
  v=list(map(st.mean,zip(*a)));print(n,'ms %.1f k starts %.1f wins %.0f %.0f %.0f %.0f max %d'%(v[2]*1000,v[5]/1e3,*v[10:14],max(x[-1]for x in a)),flush=True)
if __name__=='__main__':
 write('lkcoupled',solver());cc('lkcoupled')
 trial('jointproof','three',1,['lkcoupled:'+str(65536+m)for m in [1,6,9,33,65,137,1025,4097]],.79,80817,[1,2,4,5,6,9,12,17,20,21,23,25])
 counts('jointproof','lkcoupled')
 modes=[0,1,2,4,5,8,9,10,17,33,65,129,257,513,1025,2049,4097,8193]
 trial('coupled_a','one',0,['lkcoupled:'+str(v)for v in modes],2.5,216066)
 counts('coupled_a','lkcoupled');report(['coupled_a'])
