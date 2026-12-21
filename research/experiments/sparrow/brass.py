"""Combine three integer components into a single load. The charge
is quantized only in proposal ranking. True quality, risk and bill
always use the original integer entries and exact legal evaluator."""
from kagu import *
def fuse(z,mode=None):
 live=mode is None
 def sub(a,r,c=1):
  nonlocal z
  assert z.count(a)==c,(a,z.count(a));z=z.replace(a,r)
 top='''// Each adjacency carries the integer gain, risk and temporary
// discount. The sum of three discounts is below one. The first
// two fields use at most 19 and 12 bits even after summing.
static uint64_t junction[505][505];
static inline double discount(uint64_t a,uint64_t b){
 return double(int(a>>32)-int(b>>32))*(1./2147483648.);
}
static double fanDiscount=0;
'''
 if live:
  top+='''static int brassMode;
static ll clips=0,fans=0,shiftUp=0,shiftDown=0,verified=0,changes=0;
'''
  sub(' propagateWindows();',' propagateWindows();brassMode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"brass %ld %ld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,clips,fans,shiftUp,shiftDown,verified,changes);purse.reset();closeWindows();''')
 else:top+=f'static constexpr int brassMode={mode};\n'
 sub('static uint32_t junction[505][505];',top)
 sub('junction[u][v]=(sr(u,v)&131071)+((sr(u,v)>>17)<<19);','junction[u][v]=(junction[u][v]&0xffffffff00000000ULL)+((sr(u,v)&131071)+((sr(u,v)>>17)<<19));')
 anchor='''   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));'''
 fresh='''  {
   double credit=rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));
   unsigned quant=unsigned(credit*2147483648.+.5);
   junction[u][v]=uint32_t(junction[u][v])+(uint64_t(quant)<<32);
   CHECK
  }
  fanDiscount=brassMode&1?(brassMode&2?.5:brassMode&4?1.26:1.):0.;'''
 sub(anchor,fresh.replace('CHECK','if(credit<0||credit>=.30||quant>650000000u)abort();'if live else''))
 sub('    else relief.strength=0.;','    else relief.strength=fanDiscount=0.;')
 # Price the three candidate cuts together. Check integer sums and
 # the actual, unquantized credits on a sample chosen before acceptance.
 sub('uint32_t l=junction[u][v],h=junction[u][x]','uint64_t l=junction[u][v],h=junction[u][x]')
 sub('uint32_t ge=l+junction[y][d]+junction[o][x],old=h+junction[o][d];','uint64_t ge=l+junction[y][d]+junction[o][x],old=h+junction[o][d];')
 sub('dr=int(ge>>19)-int(old>>19);','dr=int(uint32_t(ge)>>19)-int(uint32_t(old)>>19);')
 tag='  if(z>best){\n   best=z;carry=coin;kept=w;'
 cost='''  double step=fanDiscount*discount(ge,old);
  if(brassMode&16)step=max(0.,step);
  if(brassMode&32)step=min(0.,step);
'''
 if live:
  cost+='''  ++fans;
  shiftUp+=z<=best&&z+step>best;shiftDown+=z>best&&z+step<=best;
'''
 sub(tag,cost+'  z+=step;\n'+tag)
 sub('uint32_t old=junction[a0][b0];','uint64_t old=junction[a0][b0];')
 sub('uint32_t one=junction[xi][yj],two=old+','uint64_t one=junction[xi][yj],two=old+')
 sub('uint32_t A=one+junction[xj][yk]+','uint64_t A=one+junction[xj][yk]+')
 sub('h.dEi=int(A>>19)-int(Z>>19);','h.dEi=int(uint32_t(A)>>19)-int(uint32_t(Z)>>19);')
 line='''    if(rem+pressure*d+.72*scal<=bound)continue;
    rem+=bonus=relief.local(xi,xj,xk,yi,yj,yk);'''
 change='''    if(!(brassMode&8)&&rem+pressure*d+.72*scal<=bound)continue;
    bonus=discount(A,Z);'''
 if live:
  change+='''
    ++clips;
    if(brassMode&16384){
     double exact=relief.local(xi,xj,xk,yi,yj,yk);
     if(abs(bonus-exact)>2.e-7||A>>63||Z>>63)abort();
     ++verified;
     if(!(verified&127)){
      Move chk=h;deltaBlock(s,chk);
      if(chk.dGi!=h.dGi||chk.dEi!=h.dEi||chk.dC!=h.dC)abort();
     }
    }
    if(brassMode&8192)bonus=relief.local(xi,xj,xk,yi,yj,yk);
    changes+=rem+pressure*d<=bound&&rem+bonus+pressure*d>bound;'''
 sub(line,change+'\n    rem+=bonus;')
 if live:
  # Verify all marginal cells for each price update. Restore the same
  # credit coefficients when a candidate-list rebuild changes raw data.
  sub('   if(soft&&frac>=archStart','''   if((brassMode&16384)&&fanDiscount&&!(iters&16383)){
    for(int h=0;h<N;h++){
     int p=s.p[h],q=h+1<N?s.p[h+1]:N;
     if(abs(discount(junction[p][q],0)-relief.rebate[p][q])>1e-8)abort();
    }
   }
   if(soft&&frac>=archStart''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 for m in [None,0,1,3,5,9,17]:
  z=fuse(kagu(),m);print('brass',m,len(z))
  if m is None and 'inspect'not in os.environ:(b/'brass.cpp').write_text(z)
