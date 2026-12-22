"""Look through an unavailable repair before narrowing Dunlin's search."""
from lab import *
def build(z,m=None):
 live=m is None
 def sub(a,q):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,q)
 def keep(bit):return live or (m&bit)!=0
 def d(s):return s if live else ''
 h='''struct Forward{
 CONFIG
 bool blocked(const State&s,const Move&m,double room){
  unsigned id=memo.mark(s,m);
  auto&c=memo.saved[id>>16];
  return c.when&&c.key==id&&tide.at-c.when<4800&&room<=c.room+.024*scal;
 }
'''
 if keep(4):
  h+=''' // Preserve the strongest new join. Reopen the other cut if this
 // exact change is already known to fail at the current allowance.
 bool redirect(const State&s,Move&m,double&room,double coin,double price,const WindowPenalty&w,double pressure,unsigned bits){
  int cut[]={m.a,m.b,m.c+1};
  int strong=-1;double top=-1.e12;
  for(int j=0;j<3;++j){
   int a=cut[j],b=cut[(j+1)%3];if(!a||b==N)continue;
   int x=s.p[a-1],y=s.p[b];unsigned q=junction[x][y];
   double worth=(q&524287)*.001*s.invQG-(q>>19)*.000002-res[x]-bid[y];
   if(worth>top)strong=j,top=worth;
  }
  if(strong<0)return false;
  int i=cut[strong],j=cut[(strong+1)%3],before=cut[(strong+2)%3];
  int at=i<j?i-1:j+1,end=i<j?j+1:i-1;
  int along=i<j?-1:1;
  double floor=-.31*scal;bool any=false;
  int start=(bits>>9)&3;
  for(int t=0;t<(mode&32?8:4);t++){
   int step=(start+(t>>1))&3;
   int k=t&1?end-along*step:at+along*step;
   if((t>=4)&&!(mode&64))k=before+((t&1)?1:-1)*(t/2-1);
   if(k==before||k==i||k==j||k<0||k>N||((i>j)!=(min(i,j)<k&&k<max(i,j))))continue;
   Move h;h.a=min({i,j,k});h.c=max({i,j,k})-1;h.b=i+j+k-h.a-h.c-1;
   deltaBlock(s,h);
   double val=coin+deltaF(s,h,1,price)+relief.add(s,h);
   double key=val+pressure*w.before(h);
   if(key<=floor||blocked(s,h,val))continue;
   if(!precedenceBlock(s,h))continue;
   any=true;floor=key;room=val;m=h;
  }
  return any;
 }
'''
 h+='} forwardGuide;\n'
 h=h.replace('CONFIG','int mode=0;ll blockedCount=0,eligible=0,candidates=0,rerouted=0,wins=0,branches=0,unspent=0,checked=0;'if live else 'static constexpr int mode='+str(m)+';')
 sub('static bool retried;',h+'static bool retried;')
 if live:
  sub(' propagateWindows();',' propagateWindows();forwardGuide.mode=atoi(envs("STUDY","0"));')
  sub('purse.reset();closeWindows();','''auto&pg=forwardGuide;
 fprintf(stderr,"forward %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,pg.blockedCount,pg.eligible,pg.candidates,pg.rerouted,pg.wins,pg.branches,pg.unspent,pg.checked);
 purse.reset();closeWindows();''')
 if keep(1):
  a='    // Pass the uncredited score down.'
  sub(a,d('    ++forwardGuide.eligible;\n')+'''    // If the very next recursion would be rejected by the cache,
    // leave room for another legal option in this branch.
    if((forwardGuide.mode&1)&&forwardGuide.blocked(s,h,val)){'''+d('++forwardGuide.blockedCount;')+'''continue;}
'''+a)
 if keep(2):
  a='   Reply::Trial way=reply.record(s,more,g);'
  sub(a,a+'\n   bool skipped=(forwardGuide.mode&2)&&forwardGuide.blocked(s,more,remain);')
  a='   if(backup.b&&!retried){\n    retried=true;'
  sub(a,'''   if(backup.b&&!retried){
    // Use the one branching allowance only for an actual search.
    if(!skipped)retried=true;
    '''+d('++forwardGuide.branches;forwardGuide.unspent+=!retried;'))
 if keep(8):
  a='    if(filter0.select(s,m,d,coin,fraction,invT,price,bump,'
  sub(a,'''    if((forwardGuide.mode&8)&&forwardGuide.blocked(s,m,d+coin))return;
'''+a)
 if keep(4):
  a='     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){'
  v='''     double original=d+coin;
     bool repeated=(forwardGuide.mode&4)&&forwardGuide.blocked(s,m,original);
     if(repeated){
      PRE
      if((forwardGuide.mode&16)&&((rng.s>>7)&3))return;
      if(!forwardGuide.redirect(s,m,original,coin,price,win,pressure,unsigned(rng.s)))return;
      POST
     }
     if(chainStep(s,win,m,original,price,pressure,prevDepth)){
      WIN'''
  v=v.replace('PRE',d('++forwardGuide.candidates;')).replace('WIN',d('forwardGuide.wins+=repeated;'))
  v=v.replace('POST',d('''++forwardGuide.rerouted;
      if((forwardGuide.mode&32768)&&!(forwardGuide.rerouted&31)){
       auto p=s.p;
       if(m.a<0||m.b<=m.a||m.b>m.c||m.c>=N)abort();
       rotate(p.begin()+m.a,p.begin()+m.b,p.begin()+m.c+1);
       ll x,y;fullGEi(p,x,y);
       if(fullCost(p)!=s.cost+m.dC||s.Gi+m.dGi!=x||s.Ei+m.dEi!=y)abort();
       ++forwardGuide.checked;
      }'''))
  sub(a,v)
 return z
def run():
 new('forward',build(base()));compile_all('forward')
 trial('forwardProof','one',0,['forward:'+str(v+32768)for v in (1,2,4,5,21,37,101)],.77,67007,include=[1,2,4,8,9,11,16,19,21])
 stats('forwardProof')
 arms=['forward:'+str(v)for v in (0,1,2,4,5,6,8,9,20,21,36,37,100,101)]
 trial('forward_a','two',0,arms,2.6)
 report(['forward_a']);stats('forward_a')
def stats(tag):
 rows=read([tag])
 for v in next(iter(rows.values())):
  if not v.startswith('forward:'):continue
  logs=[]
  for t,c in rows:
   a=(g/t/(c+'_'+v+'.log')).read_text().splitlines()
   logs.append(list(map(int,next(z for z in a if z.startswith('forward ')).split()[1:])))
  res=list(map(sum,zip(*logs)))
  print(v,*res,flush=True)
if __name__=='__main__':run()
