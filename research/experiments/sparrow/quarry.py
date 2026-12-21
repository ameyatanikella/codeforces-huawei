"""Retain the original assignment and seed. Use exact exchange penalties
to adjust recruitment, repair ordering, or the temporary loss discount."""
from loon import *
def approach(z,fixed=None):
 live=fixed is None
 def enabled(mask):return live or (fixed&mask)
 def sub(a,var,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a))
  z=z.replace(a,var)
 def guard(flag,code):
  if live:return 'if(quarry.mode&'+str(flag)+')'+code
  return code if enabled(flag)else''
 q=(d/'quarry.inc').read_text()
 if not live:
  q=q.replace(' int mode=0;',f' static constexpr int mode={fixed};')
  q=q.replace(' double elapsedBuild=0;\n long changes=0;','')
  q=q.replace('  mode=atoi(envs("MODE","0"));\n','').replace('  double tick=elapsed();','').replace('  elapsedBuild=elapsed()-tick;','')
  q=q[:q.index(' void show(')]+q[q.index('} quarry;'):]
  if not enabled(128):q=q[:q.index('  if(mode&128){')]+'  '+q[q.index('build(w,take,n);'):]
 sub('static double tax[505][505],toll;', 'static double toll;')
 sub('CW static vector<int>cycleCoverPath(', 'static double tax[505][505];\nHX\n'+q+'\nLX\nCW static vector<int>cycleCoverPath(')
 sub(' coverBound=0;\n for(int a=0;a<n;a++)',' quarry.start(w,nxt,n);\n coverBound=0;\n for(int a=0;a<n;a++)')
 flag='swap(weight[i][j],weight[j][i]);'
 sub(flag,flag+'swap(quarry.margin[i][j],quarry.margin[j][i]);')
 if enabled(1):
  line='return res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;'
  sub(line,'double c='+line[7:]+'\n   '+guard(1,'c=quarry.gap(u,v,c,unit);')+'return c;')
 if enabled(2|2048):
  line='  if(z<low)g=k,low=z;'
  sub(line,'  '+guard(2,'z=-quarry.gap(x,y,-z,scal);')+'\n'+line)
  line='return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);'
  sub(line,'double v='+line[7:]+'\n     '+guard(2048,'v=quarry.gap(x,y,v,scal);')+'return v;')
 if enabled(4):
  line='reg=z-(bid[v]+res[u])*r,di=abs(i+1-j),fee=r*tax[u][v];'
  sub(line,line+'\n  '+guard(4,'reg=-quarry.gap(u,v,-reg/r,1./r)*r;'))
 if enabled(8):
  # Preserve the first seed set. Rerank using the now available
  # sensitivity penalties only in the main walk.
  line=' const double live=0.874,kept=1.4,rho=.27,lambda=.05;'
  add='''{
   double u0=.001+38./QG_EST;
   for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(weight[i][j]>-1.){
    double x=res[i]+bid[j]-weight[i][j];
    weight[i][j]-=quarry.gap(i,j,x,u0)-x;
   }
   makeCandidates();
  }'''
  sub(line,' '+guard(8,add)+'\n'+line)
 if enabled(256):
  line='return (res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;'
  sub(line,'double b='+line[7:]+'\n   '+guard(256,'b=quarry.gap(x,y,b*scal,scal)/scal;')+'return b;')
 if live:
  sub('purse.reset();closeWindows();','quarry.show(iters,accepted);purse.reset();closeWindows();')
  sub('  for(int k=0;k<N-1;k++)loss[k]=risk(s.p[k],s.p[k+1]);','''  for(int k=0;k<N-1;k++){
   double h=loss[k]=risk(s.p[k],s.p[k+1]);
   if(!isfinite(h))abort();
   int i=s.p[k],j=s.p[k+1];quarry.changes+=abs(quarry.margin[i][j])>.000001;
  }''')
 assert z.count('{')==z.count('}') and 'CHECK' not in z
 return z
if __name__=='__main__':
 for m in [None,1,2,4,8,128,256,2048,2050,2051,2319]:
  z=approach(dunlin(),m);print('sensitivity',m,len(z))
  if m is None and 'inspect'not in os.environ:(b/'quarry.cpp').write_text(z)
