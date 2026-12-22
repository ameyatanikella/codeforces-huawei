from workshop import *
import azimuth
modes={'gyrfalcon':1,'longspur':5}
def core(m):
 assert m in (1,5,17,65)
 z=azimuth.make(dunlin(),m)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub(' static constexpr int mode='+str(m)+';int raw',' int raw')
 sub('  if(!(mode&1)||((mode&16)&&fan)||((mode&32)&&!fan))return false;', '  if(fan)return false;'if m==17 else '')
 sub(''' int pick(int v,int t,const State&s)const{
  int h=parent[v][t];
  return h;
 }''','')
 sub(''' if(rev&&(rose.mode&2)){
  for(int j=0;j<count;j++)invQ[a][j]=row[j]&65535;
 }''','')
 sub('if(rose.mode&1)memcpy(rose.parent,parent,sizeof parent);','memcpy(rose.parent,parent,sizeof parent);')
 sub('     if(rose.mode&&!(rose.mode&64)){','     {'if m!=65 else '     if(false){')
 sub('      if(!(rose.mode&128))rerank<true>(s,(u+N/2+1)%N);','      rerank<true>(s,(u+N/2+1)%N);')
 sub('   rose.proportion=frac<(rose.mode&256?.43:.05)?0:rose.mode&4?3:rose.mode&8?13:8;', '   rose.proportion=frac<.05?0:'+('3;'if m==5 else '8;'))
 z=z.replace('&&!(rose.mode&512)','')
 assert 'rose.mode'not in z and 'abort();'not in z
 return z
if __name__=='__main__':
 if sys.argv[1]=='build':release({k:core(v)for k,v in modes.items()},level=615,goal=66100)
 if sys.argv[1]=='test':
  tags=[]
  for j,(p,h) in enumerate([('clearing',2),('gully',0)]):
   tag='roseDiverse'+str(j)
   trial(tag,p,h,[k+'_min'for k in modes]+['azimuth:17','azimuth:65'],3.39,447451+j*241891)
   tags.append(tag);summary(tags)
