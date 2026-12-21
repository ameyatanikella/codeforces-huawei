"""Use a rank-based cost to guide intermediate rotations.
For an order x before y, the true inversion penalty is the
determinant O[x]*P[y]-O[y]*P[x]. Linearizing around the mean
gives D[x]-D[y] with D[x]=O[x]*mean(P)-P[x]*mean(O).
The additive difference stays O(1) for all rotations."""
from aim import *
def generate(z):
 z=z.replace('static inline bool quick(','''struct Facet{
 int mode;
 double p=0,q=0,mix=0,base=0;
 double adjust(const State&s,int i,int j,int k,ll bill)const{
  double px=s.PO[j]-s.PO[i],py=s.PO[k]-s.PO[i],a=s.PP[j]-s.PP[i],b=s.PP[k]-s.PP[i];
  double f=py*(j-i)-px*(k-i),g=b*(j-i)-a*(k-i);
  return base*bill+p*f-q*g;
 }
 double value(const State&s,const Move&m)const{
  return adjust(s,m.a,m.b,m.c+1,m.dC);
 }
 void reset(){mode=atoi(envs("MODE","0"));}
 void update(const State&s,double t,double price){
  int m=mode;
  double x=m&1?.15:m&2?.65:m&4?1.:m&8?-.27:m&16?-.57:.36;
  double end=m&32?.30:m&64?.54:m&128?.96:.74;
  if(m&256)x*=1.45;
  double u=clamp(1.-t/end,0.,1.);
  if(m&512)u=clamp((end-t)*6.,0.,1.);
  if(m&1024)u=1.-abs(2.*u-1.);
  if(m&2048)u*=clamp((t-.08)*5.,0.,1.);
  if(m&4096)u=sin(t*23.)*u;
  if(m&8192)x*=price;
  if(m&16384)x=0.;
  if(m&32768)x=price-1.,u=1.;
  x*=u;
  mix=x*INV_B;
  p=-mix*s.PP[N]/N;q=-mix*s.PO[N]/N;
  if(m&65536)p=0.;
  if(m&131072)q=0.;
  if(m&262144)p*=1.6;
  if(m&524288)q*=1.6;
  base=(m&1048576)?0.:mix;
 }
} facet;
static inline bool quick(''')
 z=z.replace(' const double curve=0.11,',' facet.reset();\n const double curve=0.11,')
 z=z.replace('   if(soft){\n    double u=frac/stopsoft;', '   if(soft){\n    facet.update(s,frac,price);\n    double u=frac/stopsoft;')
 z=z.replace('   d+=relief.add(s,m);','   d+=relief.add(s,m);\n   if(!m.type)d+=facet.value(s,m);')
 z=z.replace('   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;', '''   double adjust=facet.value(s,h);
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B+adjust;''')
 z=z.replace('   double val=room+deltaF(s,h,1,price)+bonus;','   double val=room+deltaF(s,h,1,price)+bonus+adjust;')
 z=z.replace('  if(z>best){\n   best=z;carry=coin;kept=w;', '''  if(!(facet.mode&2097152)){
   ll bill=(s.PO[w]-s.PO[i])*p-(s.PP[w]-s.PP[i])*q;
   z+=facet.adjust(s,i,j,w,bill);
  }
  if(z>best){
   best=z;carry=coin;kept=w;''')
 z=z.replace('purse.reset();closeWindows();','fprintf(stderr,"facet %ld %ld %.6f %.5f\\n",iters,accepted,extra,s.cost*INV_B);purse.reset();closeWindows();')
 assert z.count('facet.value')==2 and 'facet.update' in z and 'facet.adjust(s' in z
 return z
if __name__=='__main__':(b/'facet.cpp').write_text(generate(direct(linnet(),7)))
