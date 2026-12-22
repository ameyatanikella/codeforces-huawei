from common import *
def model(parent=None):
 z=base()if parent is None else parent
 def sub(a,b,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,b)
 appendix=''' double rank(int u,int v,bool backward)const{
  double old=weight[u][v]-alpha*(backward?res[u]:bid[v]);
  if(!runs||old<-100.||(backward?(mode&4096):(mode&8192)))return old;
  double mix=(mode&16384)?1.:(mode&32768)?.29:.64;
  double fresh=unit*.128*ranked[u][v];
  return old+mix*(fresh-old);
 }
 double debt(int u,int v)const{
  if(!runs||!(mode&262144))return 0;
  return unit*clamp((ranked[u][v]+2.8f)*.021f,-.16f,.055f);
 }
'''
 sub('static void makeCandidates()',source('belief').replace('} belief;',appendix+'} belief;')+'static void makeCandidates()')
 sub('return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];','return belief.rank(a,x,false)>belief.rank(a,y,false);')
 sub('double x=weight[u][v]-alpha*res[u];','double x=belief.rank(u,v,true);')
 sub('alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();','alternatives(s);if(belief.mode)belief.compute(s,belief.mode);makeCandidates();initQ(shortlist);prepareIncoming();',2)
 sub('  int k=count++;\n  while(k&&key[k-1]<value)', '''  if(belief.runs&&(belief.mode&65536))value+=.31*max(-8.f,belief.ranked[u][v]);
  int k=count++;
  while(k&&key[k-1]<value)''')
 sub(' static Pivot dual;RNG pivotRng', ''' belief.mode=atoi(envs("STUDY","0"));
 if(soft&&(belief.mode&131072)){
  belief.compute(s,belief.mode);makeCandidates();initQ(shortlist);prepareIncoming();
 }
 static Pivot dual;RNG pivotRng''')
 sub('-.002*((e>>19)*.001)-res[x]-bid[y];','-.002*((e>>19)*.001)-res[x]-bid[y]+belief.debt(x,y);')
 sub('return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);','return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001)-belief.debt(x,y);')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"belief %.7f %d %ld %ld\n",belief.spent,belief.runs,iters,accepted);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 from balanced_clock import test as trial,pace
 from clearances import extra,rematch
 pace('afterMix')
 joint=extra()
 n='lkbelief';write(n,model());cc(n)
 modes=[0,1,2,8,16,128,512,4096,8192,16384,32768,65536,131072,262144]
 tag='lkbelief_a'
 trial(tag,'balance8',1,joint+[n+':'+str(i)for i in modes]+['judge403035776','pathlk15','pathlk26','pathlk32','pathlk33','pathlk34','pathlk35','pathlk36','pathlk37'],3.6,488175)
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a*b,3)for a,b in zip(map(st.mean,zip(*vals)),[1e3,1,1e-6,.001])])
 rematch.audit(tag);report([tag])
