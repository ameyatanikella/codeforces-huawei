from ferry import virtual,route
from cpu import *
from crossing import audit
def meeting(z,m=None,checks=False):
 z=virtual(z)
 a=(D/'meet49.inc').read_text()
 if m is None:z=replace(z,' propagateWindows();',' meeting.mode=atoi(envs("TRIAL","0"));propagateWindows();')
 else:a=replace(a,' int mode=0;',f' static constexpr int mode={m};')
 if checks:
  a=replace(a,' int mode=0;',r''' int mode=0;long n=0,exact=0,closed=0;
 ~Meeting(){fprintf(stderr,"joins %ld %ld %ld\n",n,exact,closed);}''')
  a=replace(a,'  int u=BADN', '  ++n;int u=BADN')
  a=replace(a,'  // CHECK','''  ++exact;ll g0,r0;fullGEi(s.p,g0,r0);
  if(count!=N||g0!=s.Gi||r0!=s.Ei||fullCost(s.p)!=s.cost||s.cost>B)abort();
  int debt=0;
  for(int j=0;j<N;j++){
   int z=s.p[j];if(s.pos[z]!=j||w.distance(z,j)>8)abort();
   for(int x:succ[z])if(s.pos[x]<=j)abort();
   debt+=w.distance(z,j)*w.multiplier[z];
  }
  if(debt!=w.total)abort();''')
  a=replace(a,'  if(!w.total)offerBest(s);tide.record(s);return true;', '  ++closed;if(!w.total)offerBest(s);tide.record(s);return true;')
 z=replace(z,'struct Survival{',a+'\nstruct Survival{')
 z=replace(z,'  extension=recovery/invT;','''  extension=recovery/invT;
  if(soft&&fraction>=(meeting.mode&32?.54:.17)&&!(iters&(meeting.mode&64?15:meeting.mode&128?255:63))){
   if(meeting.insert(s,win,rng,price,pressure,invT))++accepted;
  }''')
 return z
if __name__=='__main__':
 a=meeting(route())
 b=meeting(kagu().replace('limitR=.50;','limitR=.34;'))
 c=audit(replace(meeting(route(),checks=True),'struct Filter{','static int debt=0;\nstruct Filter{'))
 print(len(a),len(b))
 if 'build'in sys.argv:many({'cpu_meeting':cpu(a),'cpu_meetingD':cpu(b),'meetAud':c})
