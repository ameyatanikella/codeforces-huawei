from falcon import *
from build import probe
def basin(z,study=False):
 mark='static int invK,invQ[505][12],nr[505];'
 assert z.count(mark)==1
 z=z.replace(mark,'')
 z=z.replace('static inline double deltaF(',mark+'\n'+(d/'basin.inc').read_text()+'\nstatic inline double deltaF(')
 src='  int k=count++;\n  while(k&&key[k-1]<value){'
 if study:
  z=z.replace('static void rerank(', 'static double originalRank[505][505];\nstatic void rerank(')
  z=z.replace(src,'  originalRank[u][v]=value;\n'+src)
  z=probe(z,(d/'basin_test.inc').read_text(),'testBasin(cur);')
  for text in ['originalRank[u][v]=value;','testBasin(cur);','basinTest']:assert text in z,text
  return z
 z=z.replace(src,'''  if(basin.active&&!(basin.mode&131072))value+=(basin.mode&262144?.21:basin.mode&524288?1.1:basin.mode&1048576?-.44:.55)*basin.belief(u,v);
'''+src)
 z=z.replace('double x=weight[u][v]-alpha*res[u];int t=min(11,n);','''double x=weight[u][v]-alpha*res[u];
   if(basin.active&&!(basin.mode&2097152))x+=basin.unit*(basin.mode&4194304?.19:.078)*basin.belief(u,v);
   int t=min(11,n);''')
 z=z.replace(' const double curve=0.11,',''' basin.init(atoi(envs("MODE","0")));
 double nextBasin=basin.mode&8388608?.025:basin.mode&16777216?.48:.189;
 const double curve=0.11,''')
 z=z.replace('   if(soft&&frac>=adjustAt){','''   if(soft&&frac>=nextBasin&&frac<.88){
    nextBasin=frac+(basin.mode&33554432?.267:basin.mode&67108864?.13:2.);
    basin.solve(s);
    for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}
    prepareIncoming();
   }
   if(soft&&frac>=adjustAt){''')
 z=z.replace('purse.reset();closeWindows();','basin.show(iters,accepted);purse.reset();closeWindows();')
 for k in ['basin.solve','nextBasin','basin.init','basin.show']:assert k in z,k
 assert z.count('basin.belief(u,v)')==2
 return z
if __name__=='__main__':
 (b/'basin.cpp').write_text(basin(falcon()))
 (b/'basinProbe.cpp').write_text(basin(falcon(),True))
