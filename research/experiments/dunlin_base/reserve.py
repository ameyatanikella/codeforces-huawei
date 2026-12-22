"""Dunlin can take one second path. Choose the branch along the first path
whose alternative is most promising instead of using it at the bottom."""
from lab import *
def build(z,m=None):
 live=m is None
 def sub(a,q):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,q)
 h='''struct Reserve{
 CONFIG
 int owner=-1,low=0;
 double value=-1e20;
 void reset(){
  owner=-1;low=prevDepth+1;value=-1e20;
 }
 void see(int depth,double first,double second,double val,const Move&x,const Move&y,double room){
  if(!mode)return;
  low=depth;
  double score=(mode&2)?second:(mode&4)?val:second-first;
  if(mode&8)score+=.5*second;
  if(mode&16)score+=.55*val;
  if(mode&32)score+=.03*scal*depth;
  if(mode&64)score-=.03*scal*depth;
  if(mode&128)score+=.1*scal*(x.a!=y.a&&x.c!=y.c);
  if(mode&256)score-=.1*scal*abs((x.b-x.a)-(y.b-y.a))/N;
  if(mode&512)score-=.22*room;
  if(mode&1024)score+=.22*room;
  if(score>=value)owner=depth,value=score;
 }
} reserveChoice;
'''
 sub('static bool retried;',h.replace('CONFIG','int mode=0;long long offered=0,used=0,changed=0,won=0,winExtra=0,checked=0,fall=0;'if live else f'static constexpr int mode={m};')+'static bool retried;')
 if live:
  sub(' propagateWindows();',' propagateWindows();reserveChoice.mode=atoi(envs("STUDY","0"));')
  sub('purse.reset();closeWindows();','''auto&logR=reserveChoice;
 fprintf(stderr,"reserve %ld %ld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,logR.offered,logR.used,logR.changed,logR.won,logR.winExtra,logR.checked,logR.fall);
 purse.reset();closeWindows();''')
 sub(' if(depth==prevDepth)retried=false;', ' if(depth==prevDepth){retried=false;reserveChoice.reset();}')
 a='   Reply::Trial way=reply.record(s,more,g);'
 sub(a,'''   auto& rc=reserveChoice;
   if(backup.b&&!retried){
    COUNT
    rc.see(depth,best,second,credit,more,backup,room);
   }
'''.replace('COUNT','++rc.offered;'if live else '')+a)
 sub('   if(backup.b&&!retried){\n    retried=true;', '''   if(backup.b&&!retried&&(!rc.mode||rc.owner==depth)){
    COUNT
    retried=true;'''.replace('COUNT','++rc.used;rc.changed+=rc.low!=depth;rc.fall+=prevDepth-depth;'if live else''))
 a='    if(chainStep(s,w,backup,credit,price,pressure,depth-1)){reply.write(way);return true;}'
 if live:
  sub(a,'''    if(chainStep(s,w,backup,credit,price,pressure,depth-1)){
     ++rc.won;rc.winExtra+=rc.low!=depth;
     if((rc.mode&32768)&&!(rc.won&15)){
      ++rc.checked;State x;x.init(s.p);
      if(x.cost!=s.cost||s.cost>B||s.Gi!=x.Gi||s.Ei!=x.Ei||s.pos!=x.pos||s.PO!=x.PO||s.PP!=x.PP)abort();
      int total=0;
      for(int i=0;i<N;i++){
       int u=s.p[i];total+=w.multiplier[u]*w.distance(u,i);
       for(int v:pred[u])if(s.pos[v]>=i)abort();
      }
      if(total!=w.total)abort();
     }
     reply.write(way);return true;
    }''')
 return z
def stats(tag):
 r=read([tag])
 for n in next(iter(r.values())):
  if n.startswith('reserve:'):
   q=[list(map(int,next(x for x in (g/t/(p+'_'+n+'.log')).read_text().splitlines()if x.startswith('reserve ')).split()[1:]))for t,p in r]
   a,b,n0,u,c,w,h,k,fall=map(sum,zip(*q))
   assert c<=u<=n0 and h<=w<=u
   print(n,'opportunities',n0,'used',u,'moved',c,'wins',w,h,'checks',k,'at',round(fall/u,2),flush=True)
if __name__=='__main__':
 new('reserve',build(base()));compile_all('reserve')
 trial('reserveProof','four',0,['reserve:'+str(v+32768)for v in (1,2,4,8,16,102,257,514)],.68,35151,[2,4,8,9,11,16,19,21])
 stats('reserveProof')
 trial('reserve_a','two',1,['reserve:'+str(v)for v in [0,1,2,4,8,16,32,34,36,65,66,68,128,256,514,1026]],2.55)
 report(['reserve_a']);stats('reserve_a')
