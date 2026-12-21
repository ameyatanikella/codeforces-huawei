"""Freeze a link estimate once, from the input and the first part
of each search. No judge protocol is used to learn these numbers."""
from cedar_live import *
from wigeon import preference
def full(z,until='.248',out='.84',incoming='.155',kind=0):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 assert 0<=kind<4
 table=coefs().split('},{')[kind].strip('{}')
 v=list(map(float,table.split(',')))
 # Keep the fitted feature map and coefficients identical to the live study.
 assert len(v)==24
 decl='''static float belief[505][505];
static double cedarIn;
static void makeCandidates(){'''
 sub('static void makeCandidates(){',decl)
 sub('  int k=count++;\n  while(k&&key[k-1]<value){','''  value+='''+out+'''*belief[u][v];
  int k=count++;
  while(k&&key[k-1]<value){''')
 sub('double x=weight[u][v]-alpha*res[u];int t=min(11,n);','''double x=weight[u][v]-alpha*res[u]+cedarIn*belief[u][v];int t=min(11,n);''')
 sub('swap(weight[i][j],weight[j][i]);','swap(weight[i][j],weight[j][i]);swap(belief[i][j],belief[j][i]);')
 data=(d/'cedar.inc').read_text().replace('frac>=.248','frac>='+until)+'''
 void freeze(const State&s,unsigned shortlist){
  frozen=true;
  static constexpr double coef[K]={'''+table+'''};
  cedarIn='''+incoming+'''*(.001+38*min(.01,s.invQG));
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   if(weight[u][v]<-1.e6||u==v)continue;
   auto r=features(s,u,v);
   double score=0;for(int j=0;j<K;j++)score+=coef[j]*r.x[j];
   belief[u][v]=log1p(40./(1.+exp(-clamp(score,-30.,20.))));
  }
  for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}
  prepareIncoming();
 }
} cedar;
'''
 sub('struct Filter{',data+'struct Filter{')
 sub('   if(soft&&frac>=reflect','''   if(soft&&!cedar.frozen&&!mirrored){
    cedar.see(s,frac,iters);
    if(cedar.ready(frac))cedar.freeze(s,shortlist);
   }
   if(soft&&frac>=reflect''')
 return z
def gannet():return full(dunlin())
def eider():
 # Cedar 2056, the empirical control, uses no fitted parameters.
 # Refresh the same two rankings as the full model.
 z=preference(loon(),False,'1.554','.28675')
 a='if(evidence[u][v])belief[u][v]=log(1.+40.*evidence[u][v]/count);'
 assert z.count(a)==1
 return z.replace(a,'if(u!=v&&weight[u][v]>=-1.e6)belief[u][v]=log1p(40.*float(double(evidence[u][v])/count));')
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'cedarMode'not in z and 'getenv("MODE")'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
