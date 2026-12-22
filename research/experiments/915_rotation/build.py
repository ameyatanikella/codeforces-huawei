from pathlib import Path

folder=Path(__file__).parent
base=Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
compact=""" if(!w.total&&!diff){
  ll o=s.PO[m.a],r=s.PP[m.a];
  for(int k=m.a;k<=m.c;++k){
   int v=s.p[k];const auto& z=data0[v];
   s.pos[v]=k;
   s.PO[k+1]=o+=z.o;
   s.PP[k+1]=r+=z.p;
   w.LOK[k]=z.e-k;
   w.HIK[k]=k-z.l;
   w.weight[k]=w.multiplier[v];
  }
  s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  return;
 }
"""
prefix=""" if(!w.total&&!diff&&x+y>=24){
  // A rotated prefix is the previous prefix plus a constant for its block.
  auto rotatePrefix=[&](ll* const values){
   ll* a=values+m.a+1;
   const ll middle=a[x-1],left=values[m.a]-middle,right=a[x+y-1]-middle;
   ll tmp[505];
   if(x<y){
    memcpy(tmp,a,x*sizeof(ll));
    for(int i=0;i<y;++i)a[i]=a[x+i]+left;
    for(int i=0;i<x;++i)a[y+i]=tmp[i]+right;
   }else{
    memcpy(tmp,a+x,y*sizeof(ll));
    for(int i=x-1;i>=0;--i)a[y+i]=a[i]+right;
    for(int i=0;i<y;++i)a[i]=tmp[i]+left;
   }
  };
  rotatePrefix(s.PO.data());
  rotatePrefix(s.PP.data());
  for(int k=m.a;k<=m.c;++k){
   int v=s.p[k];const auto& z=data0[v];
   s.pos[v]=k;
   w.LOK[k]=z.e-k;
   w.HIK[k]=k-z.l;
   w.weight[k]=w.multiplier[v];
  }
  s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  return;
 }
"""
marker=' int was=w.total;\n w.total+=diff;'
assert base.count(marker)==1
for name,code in [('base',''),('clean',compact),('transplant',prefix+compact)]:
 src=base.replace(marker,code+marker)
 if code:(folder/(name+'.cpp')).write_text(src)
 fixed=src.replace('static double elapsed(){','static double elapsed(){static unsigned sample=0;return ++sample*.0002;')
 (folder/(name+'_fixed.cpp')).write_text(fixed)
