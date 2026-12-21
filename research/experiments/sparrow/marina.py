from kagu import *
def earn(z,mode=None):
 live=mode is None
 def sub(a,c,count=1):
  nonlocal z
  assert z.count(a)==count,(a,z.count(a));z=z.replace(a,c)
 src=(d/'marina.inc').read_text()
 if live:
  src=src.replace(' int mode=0;', ' int mode=0;ll altered=0,paid=0,seen=0;double oldSum=0,newSum=0;')
  sub(' propagateWindows();',' propagateWindows();marina.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"marina %ld %ld %llu %llu %lld %lld %lld %.10f %.10f\\n",iters,accepted,marina.tries,marina.wins,marina.altered,marina.paid,marina.seen,marina.oldSum,marina.newSum);purse.reset();closeWindows();''')
 else:src=src.replace(' int mode=0;',f' static constexpr int mode={mode};')
 sub('struct Relief{',src+'\nstruct Relief{')
 sub('  limit=.70*unit;', '  limit=.70*unit;marina.begin();')
 sub('   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));','''  {
   double candidate=clamp(risk(u,v)-hurdle,0.,limit);
   double old=strength*candidate;
   double adjusted=clamp(old*marina.weight(u,v),0.,strength*limit);
   rebate[u][v]=float(adjusted);
   CHECK
  }'''.replace('CHECK','''auto& r=marina;r.altered+=abs(old-adjusted)>1.e-10;r.oldSum+=old;r.newSum+=adjusted;r.paid+=old>0;
   if(r.mode&32768){
    auto& c=r.edge(u,v);
    if(c.wins>c.tries||r.wins>r.tries||adjusted<0||adjusted>strength*limit)abort();
    if((r.mode&3)==0&&old!=adjusted)abort();
    r.seen++;
   }'''if live else ''))
 sub('  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);','''  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);
  auto* outcome=marina.open(u,v,depth);''')
 sub('    turn(s,w,h,p);return true;', '    turn(s,w,h,p);marina.done(outcome,s,u,v);return true;')
 sub('{reply.write(way);return true;}','{reply.write(way);marina.done(outcome,s,u,v);return true;}',2)
 assert z.index('prevDepth')<z.index('struct Marina')
 return z
if __name__=='__main__':
 z=earn(kagu());print('marina',len(z))
 if 'inspect'not in os.environ:(b/'marina.cpp').write_text(z)
