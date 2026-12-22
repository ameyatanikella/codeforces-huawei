"""Track the final neighbors for all endpoints affected by a completed rotation.
Derive old neighbors from the three new seams saved by the chain, at no cost on failed paths."""
from lab import *
from round2 import recall
def build(source,m=None):
 z=recall(source,34)
 live=m is None
 def sub(a,b,k=1):
  nonlocal z
  assert z.count(a)==k,(a,z.count(a));z=z.replace(a,b)
 sub(' static constexpr int mode=34;', ' static constexpr int mode=34;\n '+('int how=0;long long installed=0,offered=0,won=0;'if live else f'static constexpr int how={m};'))
 if live:
  sub(' propagateWindows();',' propagateWindows();remembered.how=atoi(envs("STUDY","0"));')
  sub('purse.reset();closeWindows();','''auto&v=remembered;
 fprintf(stderr,"neighbor %ld %ld %lld %lld %lld\\n",iters,accepted,v.installed,v.offered,v.won);
 purse.reset();closeWindows();''')
 a=' int offer(const State&s,int g,Chronicle::Trio*opt,int tc){'
 sub(a,'''
 void finalize(const State&s,int depth){
  if(!(how&3)||((how&3)==2&&depth!=prevDepth))return;
  for(int k=0;k<3;k++){
   int u=tails[depth][k],v=heads[depth][(k+1)%3];
   if(u<0||v<0)continue;
   int y=s.at(s.pos[u]+1),x=s.at(s.pos[v]-1);
   if(y==v)continue;
   if(how&4){
    if(y<0||x<0)continue;
    if(weight[u][y]+weight[x][v]<weight[u][v]+res[x]+bid[y]-.22*scal)continue;
   }
   learn(u,v,x,y);
   CHECK
  }
 }
'''.replace('CHECK','++installed;'if live else '')+a)
 # Old pairs are (tail[0],head[1]), (tail[1],head[2]), (tail[2],head[0]).
 sub('turn(s,w,h,p);reply.write(completed,s);return true;', 'turn(s,w,h,p);reply.write(completed,s);remembered.finalize(s,depth);return true;')
 sub('reply.write(way,s);return true;','reply.write(way,s);remembered.finalize(s,depth);return true;',2)
 a='  int x=left.next,y=right.next;'
 sub(a,a+'''
  if(how&8){
   if(x==u)x=left.alt;
   if(y==v)y=right.alt;
  }''')
 sub('  int stop=tc;','  int stop=tc;')
 a='  return tc;\n }\n} remembered;'
 sub(a,'''  if((how&16)&&tc==stop&&left.alt>=0&&right.alt>=0){
   int p=s.pos[left.alt]+1,q=s.pos[right.alt];
   if(how&32){
    if(i!=g&&q!=g)add(g,q,i);
    if(p!=g&&j!=g&&j<N)add(g,j,p);
   }
   if(p!=g&&q!=g)add(g,q,p);
  }
  CHECK
'''.replace('CHECK','offered+=tc-stop;'if live else '')+a)
 if live:
  sub('  tc=remembered.offer(s,g,options,tc);','  int initial=tc;tc=remembered.offer(s,g,options,tc);')
  sub('    auto completed=reply.record(s,h,g);','    remembered.won+=t< -initial;auto completed=reply.record(s,h,g);')
 return z
def stats(tag):
 d=read([tag])
 for n in sorted(next(iter(d.values()))):
  if not n.startswith('continuity:'):continue
  r=[list(map(int,next(y for y in (g/k/(c+'_'+n+'.log')).read_text().splitlines()if y.startswith('neighbor ')).split()[1:]))for k,c in d]
  it,ac,s,h,w=map(sum,zip(*r))
  print(n,'steps M',round(it/1e6,1),'remembered',s,'offered',h,'directly accepted',w)
if __name__=='__main__':
 new('continuity',build(base()));compile_all('continuity')
 trial('continuity_a','five',1,['continuity:'+str(i)for i in [0,1,2,5,6,8,9,10,13,16,17,25,48,49,57]]+['dunlin05'],2.55)
 stats('continuity_a');report(['continuity_a'])
