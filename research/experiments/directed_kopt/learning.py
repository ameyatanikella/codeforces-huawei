from matched import compare
from common import *
from balanced_clock import test
from direct import local
n='lklearn'
def build(mode=None,parent=None):
 z=parent or (root/'research/sources/former_names/solver_pathlk36.cpp').read_text()
 mem=source('opening')
 if mode is not None:
  mem=mem.replace(' int mode=0;',f' static constexpr int mode={mode};')
  mem=mem[:mem.index(' long trials')]+mem[mem.index(' Unit& point'):]
  mem=mem[:mem.index('  ++trials;')]+mem[mem.index('  double diff='):]
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;',mem+'static bool retried;')
 sub('  if(z<low)g=k,low=z;', '''  if(opening.mode&1)z-=opening.factor()*scal*opening.value(x,y);
  if(z<low)g=k,low=z;''')
 sub(' if(g>0){\n  int u=s.p[g-1],v=s.p[g];', ''' int from=-1,to=-1;double lost=0;
 if(g>0){
  from=s.p[g-1];to=s.p[g];
  unsigned id=junction[from][to];
  lost=res[from]+bid[to]-(id&524287)*.001*s.invQG+(id>>19)*.000002;
 }
 auto result=[&](bool ok){return opening.update(from,to,lost,room,ok);};
 if(g>0){
  int u=s.p[g-1],v=s.p[g];''')
 sub('     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);', '''     if(opening.mode&2)q+=opening.factor()*scal*opening.value(x,y);
     return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);''')
 i=z.index(' auto result=[&](bool ok)');j=z.index(' Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1]',i)
 v=z[i:j];assert v.count('return true;')>=4
 z=z[:i]+v.replace('return true;','return result(true);')+z[j:]
 sub('cell={index,tide.at,budget};return false;','cell={index,tide.at,budget};return result(false);')
 sub('  bool accept=key>=boundary;', '''  if(opening.mode&4){
   int x=d0==h?a-1:d1==h?b-1:c-1,y=d0==h?b:d1==h?c:a;
   if(x>=0&&y<N)key+=(opening.mode&4096?-1.:1.)*opening.factor()*opening.value(s.p[x],s.p[y]);
  }
  bool accept=key>=boundary;''')
 sub('  bool branch=depth&&!retried;' if '  bool branch=depth&&!retried;'in z else '  const bool branch=depth&&!retried;', '''  const bool branch=depth&&!retried;''')
 if mode is None:
  sub(' scan=2;term=.6;', ' opening.mode=atoi(envs("STUDY","0"));scan=2;term=.6;')
  sub('purse.reset();closeWindows();',r'''auto& oo=opening;
 fprintf(stderr,"value %ld %ld %ld %ld %ld %.7f %.7f\n",iters,accepted,oo.trials,oo.success,oo.seen,oo.pred,oo.base);
 purse.reset();closeWindows();''')
 else:assert all(t not in z for t in ['STUDY','abort();','fprintf(stderr'])
 return z
def stats(tag):
 for arm in sorted(next(iter(read([tag]).values()))):
  if not arm.startswith(n+':'):continue
  data=[list(map(float,p.read_text().split()[1:]))for p in(g/tag).glob('*_'+arm+'.log')]
  v=list(map(st.mean,zip(*data)));print(arm,'steps %.2fM trials %.0f success %.1f%% return %.1f%% Brier %.5f vs %.5f'%(v[0]/1e6,v[2],100*v[3]/max(1,v[2]),100*v[4]/max(1,v[2]),v[5]/max(1,v[4]),v[6]/max(1,v[4])))
def pilot():
 write(n,build());cc(n)
 tag='lklearn_a'
 from sixpace import use_recent
 use_recent()
 arms=[0,1,2,4,3,5,6,7,15,23,39,71,135,263,519,1031,2055,4103]
 a=[n+':'+str(t)for t in arms]+['judge403035776','pathlk47~','pathlk65~']+['pathlk'+str(v)for v in [36,47,55,64,65,70,79,81,82]if(g/('pathlk'+str(v))).exists()]
 test(tag,'balance59',0,a,3.6,749285)
 stats(tag);compare(a,[tag]);local(a,[tag])
if __name__=='__main__':
 from sequential import run
 run('orthogonal');pilot();run('afterlearn')
