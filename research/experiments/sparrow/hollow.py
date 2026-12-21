from kagu import *
def localize(z,mode=None):
 live=mode is None
 def sub(a,t,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,t)
 src=(d/'hollow.inc').read_text()
 if live:
  src=src.replace(' int mode=0;',' int mode=0;ll samples=0,changed=0,recent=0,seen=0,writes=0;')
  src=src.replace('  COUNT','  writes++;').replace('  TEST','''  if(x<0||x>=N||s.p[s.pos[x]]!=x)abort();
  samples++;changed+=x!=u;recent+=now-stamp[x]<unsigned(span);seen+=now-stamp[u]<unsigned(span);''')
  sub(' propagateWindows();',' propagateWindows();hollow.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''purse.reset();closeWindows();
 if((hollow.mode&32768)&&!BEST.p.empty()&&(abs(scoreF(BEST.p)-BEST_F)>1.e-7||!validOrder(BEST.p)||BEST.cost>B))abort();
 fprintf(stderr,"hollow %ld %ld %lld %lld %lld %lld %lld\\n",iters,accepted,hollow.writes,hollow.samples,hollow.changed,hollow.recent,hollow.seen);''')
 else:src=src.replace(' int mode=0;',f' static constexpr int mode={mode};').replace('  TEST','').replace('  COUNT','')
 sub('static int oldP=2',src+'\nstatic int oldP=2')
 for key,code,bit in [(' int id=0,x=s.pos[u],e=tableQ','r',256),(' int i=s.pos[u]+1,e=tableQ','a',512)]:
  if live or not mode&bit:
   sub(key,(' if(!(hollow.mode&%d))'%bit if live else ' ')+f'hollow.sample(s,u,{code});\n'+key)
 sub('purse.reset();mirror(s,win,shortlist);','hollow.size=0;purse.reset();mirror(s,win,shortlist);')
 sub('    turn(s,w,h,p);return true;','    turn(s,w,h,p);hollow.save(s,h);return true;')
 sub('if(!m.type){turn(s,win,m,diff);}', 'if(!m.type){turn(s,win,m,diff);'+('if(!(hollow.mode&1024))'if live else '')+'hollow.save(s,m);}')
 sub('    if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','    if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){\n      for(int x:tails[prevDepth])hollow.put(x);')
 sub('{reply.write(way);return true;}','{for(int x:tails[depth-1])hollow.put(x);reply.write(way);return true;}',2)
 return z
if __name__=='__main__':
 z=localize(kagu());print('hollow',len(z))
 if 'inspect'not in os.environ:
  with (b/'hollow.cpp').open('x')as f:f.write(z)
