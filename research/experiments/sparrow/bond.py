from loon import *
def join(z,fixed=None):
 dyn=fixed is None
 def test(h):return dyn or (fixed&h)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 src=(d/'bond.inc').read_text()
 if not dyn:
  assert not (fixed&(65536|131072))
  src=src.replace(' int mode=0;',f' static constexpr int mode={fixed};')
  src=src.replace('  mode=atoi(envs("MODE","0"));\n  if(mode&131072)return;','')
  src=src[:src.index('   if((mode&65536)')]+src[src.index('   for(int k=0;k<2;k++){'):]
  src=src.replace(' ll verified=0;double total=0;','').replace('    total+=relief;','')
  src=src[:src.index(' void show(')]+src[src.index('} bond;'):]
  if not test(64|128|256|512|1024):
   src=src.replace('double contact[505][505]{},factor','double factor').replace('    contact[u][v]=factor*relief;','').replace('tax[u][v]+=contact[u][v];','tax[u][v]+=factor*relief;')
 sub('static void edgePrices(',src+'\nstatic void edgePrices(')
 sub('slotPrices();edgePrices','slotPrices();bond.compute();edgePrices')
 if test(64|128|256|512|1024):
  sub('swap(tax[i][j],tax[j][i]);','swap(tax[i][j],tax[j][i]);swap(bond.contact[i][j],bond.contact[j][i]);')
 if test(64):sub('v-max(v,BESTV[a])-gammaX*bid[b],a','v-max(v,BESTV[a])-gammaX*bid[b]-((bond.mode&64)?bond.contact[a][b]:0.),a')
 if test(128):sub('  int k=count++;\n  while(k&&key[k-1]<value){','  if(bond.mode&128)value-=r*bond.contact[u][v];\n  int k=count++;\n  while(k&&key[k-1]<value){')
 if test(256):
  sub('double x=weight[u][v]-alpha*res[u];int t=min(11,n);','double x=weight[u][v]-alpha*res[u]-((bond.mode&256)?bond.contact[u][v]:0.);int t=min(11,n);')
 if test(512):sub('  if(z<low)g=k,low=z;', '   if(bond.mode&512)z-=bond.contact[x][y];\n  if(z<low)g=k,low=z;')
 if test(1024):
  sub('   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));','''   rebate[u][v]=float(strength*(clamp(risk(u,v)-hurdle,0.,limit)
    -((bond.mode&1024)?min(.35*unit,bond.contact[u][v]):0.)));''')
  # A negative potential changes the shortcut for a bound, so never
  # prune on the old rebate bound alone where a negative term may apply.
  sub('    if(rem+pressure*d+.72*scal<=bound)continue;', '    if(!(bond.mode&1024)&&rem+pressure*d+.72*scal<=bound)continue;')
 if test(2048):
  sub('initprice=.35,','initprice=(bond.mode&2048?.68:.35),')
 if dyn:sub('purse.reset();closeWindows();','bond.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 for k in [None,0,2,66,260,512,1024,1024+2048]:
  z=join(dunlin(),k)
  assert z.count('{')==z.count('}')
  print(k,len(z))
  if k is None:(b/'bond.cpp').write_text(z)
