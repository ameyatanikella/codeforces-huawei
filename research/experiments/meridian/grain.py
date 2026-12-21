from north import *
def grain(z,mode=None,proof=False):
 z=replace(z,'struct Reply{',(D/'grain.inc').read_text()+'\nstruct Reply{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n grain.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'    else relief.strength=0.;','    else relief.strength=0.;\n    grain.build(s);')
 z=replace(z,'   if(soft&&frac>=archStart','   if(soft)grain.refresh(s);\n   if(soft&&frac>=archStart')
 a=z.index('static bool chainStep(');b=z.index('// Track connections that persist',a)
 q=z[a:b]
 q=replace(q,'  int a0=s.p[g-1],b0=s.p[g];uint32_t old=junction[a0][b0];','''  auto old=grain.get(u,v);
  double rate=price*INV_B,guard=grain.slack;''')
 q=section(q,'   int xi=i==g?', '   ll po=s.PO[i]', '''   int xi=s.p[i-1],yi=i<N?s.p[i]:N,xj=j?s.p[j-1]:N,yj=s.p[j];
   auto one=grain.get(xi,yj),two=old+(i==g?grain.get(xj,yj):grain.get(xi,yi));
   const uint64_t*row=grain.terms+xj*grain.width;
''')
 q=section(q,'    int xk=k?', '   // Equal triples', '''    int xk=k?s.p[k-1]:N,yk=k<N?s.p[k]:N;
    auto bot=grain.terms+xk*grain.width;
    auto e1=row[yk],e2=bot[yi],e3=bot[yk];
    auto plus=one+e1+e2,minus=two+e3;
    double delta=grain.unit*int32_t(uint32_t(plus>>32)-uint32_t(minus>>32));
    h.dC=(s.PO[k]-po)*P2-(s.PP[k]-pp)*O2;
    double rem=room+delta-rate*h.dC;
    int d=w.before(h);
    if(rem+guard+pressure*d<=bound)continue;
    if(h.dC>0&&s.cost+h.dC>B)continue;
    int p=w.delta(s,h,d,[&](int z){return rem+guard<=pressure*z+bound;});
    if(p==w.forbidden||rem+guard<=pressure*p+bound)continue;
    uint32_t A=uint32_t(plus),Z=uint32_t(minus);
    h.dGi=int(A&524287)-int(Z&524287);h.dEi=int(A>>19)-int(Z>>19);
    double val=rem+dlogqFast(s.G,s.invQG,.001*h.dGi)-grain.slope*h.dGi;
    // EXACT-DIAGNOSTIC
    double gain=val-p*pressure;
    if(gain<=bound)continue;
''')
 if proof:
  q=replace(q,'    // EXACT-DIAGNOSTIC','''    Move check=h;deltaBlock(s,check);
    if(check.dC!=h.dC||check.dGi!=h.dGi||check.dEi!=h.dEi)abort();
    double exact=room+deltaF(s,h,1,price)+relief.add(s,h);
    if(fabs(val-exact)>8*grain.unit+3e-9)abort();''')
 q=section(q,'    auto weak=[&](int x,int y){','    if(gain<=(branch?second:best))', '''    double xa=xi==N||yj==N?0.:grain.loss(one);
    double xb=xj==N||yk==N?0.:grain.loss(e1);
    double xc=xk==N||yi==N?0.:grain.loss(e2);
    double hi=max({xa,xb,xc}),mid=xa+xb+xc-hi-min({xa,xb,xc});
    double add=weightR*hi;
    if(grain.credit==1)add=.57*hi-.13*mid+.072*scal;
    else if(grain.credit==2)add=1.13*hi-.09*mid;
    else if(grain.credit==3){
     double x=xa,y=xb,z=xc;
     if(relief.strength)x+=relief.rebate[xi][yj],y+=relief.rebate[xj][yk],z+=relief.rebate[xk][yi];
     add=.56*hi-.122*mid+.12*max({x,y,z});
    }
    gain+=min(ceiling,add);
''')
 z=z[:a]+q+z[b:]
 z=replace(z,'  if(from>to)return true;', '''  if(from>to)return true;
  if(from==to){
   int d=max(0,max(LOK[from]-sh,HIK[from]+sh));
   if(d>8)return false;
   diff+=d*weight[from];return !reject(diff);
  }''')
 return z.replace('limitR=.50;','limitR=.34;').replace('fade=.058','fade=.075')
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 from reserve import reserve
 def make(p):
  return {'grain':grain(kagu(),None,p),'grainR':grain(reserve(kagu(),4),None,p)}
 z=make(False)
 if len(sys.argv)>1:
  cpumany(z)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in make(True).items()})
 else:print({k:len(v)for k,v in make(True).items()})
