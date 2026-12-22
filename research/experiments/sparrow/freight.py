from workshop import *
audit='''
   if(d<0)abort();
   ++pairs;charged+=d>0;
   if((mode&32768)&&((pairs*443U+unsigned(u+v))%57==0)){
    ll bill=0;
    if(!side[u][v])bill=max(0LL,O[u]*PIN[v]-O[v]*PIN[u]);
    for(int x=0;x<N;x++)if(x!=u&&x!=v){
     auto solo=[&](int a){
      ll left=O[x]*PIN[a],right=O[a]*PIN[x];
      return side[a][x]>0?left:side[a][x]<0?right:min(left,right);
     };
     bool l=side[u][x]>=0&&side[v][x]>=0,r=side[u][x]<=0&&side[v][x]<=0;
     if(!l&&!r)abort();
     ll c=1LL<<61;
     if(l)c=min(c,O[x]*(PIN[u]+PIN[v]));
     if(r)c=min(c,(O[u]+O[v])*PIN[x]);
     bill+=c-solo(u)-solo(v);
    }
    if(bill!=d){
     fprintf(stderr,"charge mismatch %d %d %lld %lld\\n",u,v,bill,d);
     abort();
    }
    ++checked;
   }
'''
modes=[0,1,2,6,10,18,22,34,66,98,130,162,194,226,258,322,354,514]
def make(z,mode=None):
 live=mode is None
 def on(i):return live or mode&i
 def sub(a,h):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,h)
 h=(d/'freight.inc').read_text()
 h=h.replace('CONF','int mode=0;'if live else'static constexpr int mode='+str(mode)+';')
 h=h.replace('VERIFY',audit if live else'')
 h=h.replace('START','int pairs=0,charged=0,checked=0;mode=atoi(envs("MODE","0"));double began=elapsed();'if live else'')
 h=h.replace('STOP','fprintf(stderr,"freight %d %d %d %.6f\\n",pairs,charged,checked,elapsed()-began);'if live else'')
 if not live and not on(64|128|256|512):
  h=h.replace('double charge[505][505];','').replace('charge[u][v]=q;','')
 a='static void edgePrices(double t){';sub(a,h+'\n'+a)
 sub('toll=.15;slotPrices();edgePrices(', 'toll=.15;slotPrices();freight.init();edgePrices(')
 if on(64|128|256|512):
  sub('swap(tax[i][j],tax[j][i]);','swap(tax[i][j],tax[j][i]);swap(freight.charge[i][j],freight.charge[j][i]);')
 if on(64):
  # A high pair bill makes a low edge price alone insufficient to keep it.
  a='-.002*((e>>19)*.001)-res[x]-bid[y];'
  sub(a,a+'\n  if(freight.mode&64)z-=.43*min(scal,freight.charge[x][y]);')
 if on(128):
  a='return q-(e&524287)*.001*s.invQG+.002*((e>>19)*.001);'
  sub(a,a[:-1]+'+((freight.mode&128)?.55*min(scal,freight.charge[x][y]):0.);')
 if on(256):
  a='return res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;'
  sub(a,a[:-1]+'+((freight.mode&256)?.48*min(scal,freight.charge[u][v]):0.);')
 if on(512):
  a='  int k=count++;\n  while(k&&key[k-1]<value)'
  sub(a,'  if(freight.mode&512)value-=1.8*min(1.,r*freight.charge[u][v]);\n'+a)
 return z
if __name__=='__main__':save('freight',safe(make(dunlin())))
