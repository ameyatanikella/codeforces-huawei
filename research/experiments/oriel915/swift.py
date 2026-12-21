from thin import *
def fastarc(z=None):
 z=z or lean()
 # Keep exact gain and risk on the low side. Store the soft score excluding
 # the variable gain at nanounit precision. Three lower fields fit one word.
 z=one(z,'static bool retried;', '''struct Arcs{
 uint64_t a[505][505];
 void refresh(){
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   uint32_t e=junction[i][j];
   int c=(relief.strength?int(1.e9*relief.rebate[i][j]+.5):0)-2000*int(e>>19);
   a[i][j]=(uint64_t(uint32_t(c))<<32)|e;
  }
 }
} ratesA;
static bool retried;''')
 z=one(z,' if(shortlist)initQ(shortlist);',' if(shortlist){initQ(shortlist);ratesA.refresh();}')
 z=one(z,'    else relief.strength=0.;','    else relief.strength=0.;\n    ratesA.refresh();')
 z=one(z,'  int a0=s.p[g-1],b0=s.p[g];uint32_t old=junction[a0][b0];', '''  int a0=s.p[g-1],b0=s.p[g];uint64_t old=ratesA.a[a0][b0];
  const double priceC=price*INV_B,qSlope=.001*s.invQG;
  const int *path=s.p.data(),*positions=s.pos.data();''')
 z=one(z,'   uint32_t one=junction[xi][yj],two=old+(i==g?junction[xj][yj]:junction[xi][yi]);', '''   uint64_t one=ratesA.a[xi][yj],two=old+(i==g?ratesA.a[xj][yj]:ratesA.a[xi][yi]);''')
 z=rep(z,'    uint32_t A=one+junction[xj][yk]', '   if(rem+pressure*d<=bound)', '''    uint64_t vx=ratesA.a[xj][yk],vy=ratesA.a[xk][yi];
    uint64_t A=one+vx+vy,Z=two+ratesA.a[xk][yk];
    h.dGi=int(A&524287)-int(Z&524287);
    h.dC=(s.PO[k]-po)*P2-(s.PP[k]-pp)*O2;
    double soft=int32_t((A>>32)-(Z>>32))*1.e-9;
    double rem=room+h.dGi*qSlope+soft-h.dC*priceC;
    int d=w.before(h);
''')
 z=one(z,'   double val=room+deltaF(s,h,1,price)+bonus;', '''   if(s.cost+h.dC>B&&h.dC>0)continue;
   h.dEi=int(uint32_t(A)>>19)-int(uint32_t(Z)>>19);
   double val=room+soft-h.dC*priceC+dlogqFast(s.G,s.invQG,.001*h.dGi);''')
 z=one(z,'    auto weak=[&](int x,int y){', '    auto weak=[&](int x,int y,uint32_t e){')
 z=one(z,'     uint32_t e=junction[x][y];\n     return q-', '     return q-')
 z=one(z,'weak(xi,yj),weak(xj,yk),weak(xk,yi)','weak(xi,yj,one),weak(xj,yk,vx),weak(xk,yi,vy)')
 p=z.index('  const int *path=s.p.data(),*positions=s.pos.data();')
 q=z.index('  if(more.b){',p)
 z=z[:p]+z[p:q].replace('s.p[','path[').replace('s.pos[','positions[')+z[q:]
 return z
def simple(z):
 z=rep(z,'   int z=limit==n?(z0>>1)', '   if(i==j||i==j+1)continue;','''   int i=g,j=g;
   int gap=len;
   if(t<0){
    i=options[~t].i;j=options[~t].j;
   }else{
    int z=limit==n?(z0>>1)+((z0&1)?limit:0):z0;
    if(z<limit)j=positions[PREF[u*24+z]&65535];
    else i=positions[invQ[v][z-limit]]+1;
    if(++z0==span)z0=0,++len;
   }
''')
 z=one(z,'    if(!w.freeAll&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8))continue;', '    if(!w.freeAll&&((w.HIK[L]+D-C>8)|(w.LOK[C]+C-L>8)))continue;')
 z=one(z,'   if(rem+pressure*d<=bound)continue;', '''   if(rem+pressure*d<=bound)continue;''')
 return z
def swift():return trial(fastarc())
def flex():return trial(simple(fastarc()))
if __name__=='__main__':
 from concurrent.futures import ThreadPoolExecutor
 def f(name):build(name,globals()[name]())
 with ThreadPoolExecutor(3)as pool:list(pool.map(f,sys.argv[1:]))
