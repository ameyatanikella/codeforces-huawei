from make import D,base,substitute as sub
from pathlib import Path
s0=base
def lock(name,s):
 assert s0[s0.index('struct Trellis{'):s0.index('static Trellis net;')] in s
 assert s0[s0.index('struct Flow{'):s0.index('static void anneal(')] in s
 assert 'FILM' not in s
 (D/(name+'.cpp')).write_text(s)
def learn(s):
 inc=(D/'learn.inc').read_text()
 inc=inc[:inc.index(' double coef')]+' static constexpr double coef=.55,pop=0;\n'+inc[inc.index(' double eval'):]
 inc='''// Score each link by its association with above-average results in
// batches of 32 snapshots. Shrink rare observations and expire old evidence.
// This affects candidate ranking alone. Scoring and acceptance are unchanged.
'''+inc
 s=sub(s,'static void rerank(',inc+'static void rerank(')
 s=sub(s,'  int k=count++;\n  while(k&&key[k-1]<value)', '''  if(critic.stamp-critic.last[u][v]<=4)value+=critic.reward[u][v];
  int k=count++;
  while(k&&key[k-1]<value)''')
 return sub(s,'if(mainPass&&shortlist)net.save(s,frac);','''if(mainPass&&shortlist&&frac>=net.next&&net.n<net.size){
    net.save(s,frac);
    critic.teach(s,win,net.n,net.p,scal);
   }''')
def multi(s):
 inc='''// Retain a deep provisional route before the original rollback.
// Only alternate samples can be replaced. An unfinished repair has
// to pass the same final validation as every other reconstructed order.
struct Rejected {
 double best=-1e30;
 short order[505];
 void observe(const State&s,const WindowPenalty&w,int depth,double room){
  if(depth==prevDepth)return;
  double score=room/scal-.17*w.total+.2*(prevDepth-depth);
  if(score<=best)return;
  best=score;
  copy_n(s.p.data(),N,order);
 }
} rejected;
'''
 s=sub(s,'static bool chainStep(',inc+'static bool chainStep(')
 s=sub(s,' Move inv;inv.a=m.a;',' rejected.observe(s,w,depth,room);\n Move inv;inv.a=m.a;')
 return sub(s,'if(mainPass&&shortlist)net.save(s,frac);','''if(mainPass&&shortlist&&frac>=net.next&&net.n<net.size){
    net.save(s,frac);
    if((net.n&1)&&rejected.best>-1e29)copy_n(rejected.order,N,net.p[net.n-1]);
    rejected.best=-1e30;
   }''')
lock('quarry',learn(s0))
lock('strata36',multi(s0))
