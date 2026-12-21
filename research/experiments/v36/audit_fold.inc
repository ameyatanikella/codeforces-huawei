  // At every sampled boundary, compare the entire dynamic program with
  // all single forward movements of a run ending at the same boundary.
  RNG sample(917735+frames);
  for(int mode=0;mode<3;mode++){
   double largest=0.,single=0.,whole=0.,profit=0.,costpart=0.,risk=0.,gain=0.,windows=0.,maximum=0.,singlemax=0.;
   int small=0,possible=0,useful=0,many=0,three=0,strict=0,retained=0,both=0,taken=0,real=0;
   int q=0;long long calls=0;
   int length=mode==0?28:64;
   machine.size=mode==0?4:6;
   machine.reach=mode==0?8:16;
   RNG choose(3101);
   for(int rev=0;rev<2;rev++)for(int z=0;z<48;z++){
    int l=sample.range(N-length+1),r=l+length;
    if(mode==2){
     double low=1.e15;
     for(int k=0;k<5;k++){
      int at=1+choose.range(N-1);int x=s.p[at-1],y=s.p[at];
      double v=sv(x,y)*s.invQG-.002*rv(x,y);
      if(v<low){
       low=v;if(rev)l=at,r=min(N,l+length);
       else r=at,l=max(0,r-length);
      }
     }
    }
    ++q;
    Folding::Pick pick;
    assert(machine.solve(s,w,l,r,rev,price,pressure,0,0,pick));
    double base=0;auto no=[](int){return false;};
    for(int d=1;d<=machine.size&&d<r-l;d++)for(int i=1;i+d<=r-l;i++){
     Move m;
     if(rev)m.a=l,m.b=l+d,m.c=l+d+i-1;
     else m.a=r-d-i,m.b=r-d,m.c=r-1;
     ++calls;deltaBlock(s,m);
     double f=m.dGi*.001*s.invQG-.000002*m.dEi-price*INV_B*m.dC;
     int before=w.before(m);
     if(f+pressure*before<=base)continue;
     int delta=w.delta(s,m,before,no);
     if(delta==w.forbidden||f-pressure*delta<=base||!precedenceBlock(s,m))continue;
     base=f-pressure*delta;
    }
    assert(pick.upper>=base-1.e-9);
    single+=base;whole+=pick.upper;
    singlemax=max(singlemax,base);maximum=max(maximum,pick.upper);
    possible+=base>1.e-11;
    if(pick.upper<=1.e-11)continue;
    ++useful;
    many+=pick.groups>=2;three+=pick.groups>=3;
    strict+=base<1.e-11;taken+=pick.taken;
    if(pick.profit<=0)continue;
    auto t=s;auto u=w;Folding::apply(t,u,pick);
    double value=t.F()-s.F()-(price-1)*(t.cost-s.cost)*INV_B-pressure*(u.total-w.total);
    // The timed acceptance uses fourth-order log1p near zero. Check both
    // the exact score and the series independently of the timed predicate.
    double x=(t.G-s.G)/(Qsum+s.G), exact=log1p(x);
    double approx=fabs(x)>=.05||s.invQG>1||Qsum+t.G<1?exact:x-x*x/2+x*x*x/3-x*x*x*x/4;
    assert(fabs(t.F()-s.F()-exact+(t.cost-s.cost)*INV_B+.002*(t.E-s.E))<1.e-10);
    assert(fabs(value+x-exact-pick.upper)<1.e-9&&value<=pick.upper+1.e-10);
    assert(fabs(pick.profit-value-approx+exact)<1.e-10);
    assert(fabs(approx-exact)<=pow(fabs(x),5)/(5*(1-min(.05,fabs(x))))+1.e-12);
    double discrepancy=fabs(pick.profit-value);
    largest=max(discrepancy,largest);small+=discrepancy>=1.e-9;
    gain+=logq(t.G)-logq(s.G);costpart+=(s.cost-t.cost)*INV_B;risk+=.002*(s.E-t.E);
    windows+=pressure*(w.total-u.total);profit+=value;retained+=matches(t.p,0)-matches(s.p,0);both+=matches(t.p,1)-matches(s.p,1);++real;
    if(pick.groups>=3&&base<1.e-11&&value>.22*scale&&firstExample){
     firstExample=false;
     fprintf(stderr,"epoch,%.2f,mode,%d,start,%d,end,%d,reverse,%d,single,%.12g,tangent,%.12g,actual,%.12g,groups,%d,price,%.12g,pressure,%.12g\n",levels[frames],mode,l,r,rev,base,pick.upper,value,pick.groups,price,pressure);
     for(auto*order:{&s,&t}){
      for(int u:order->p)fprintf(stderr,"%d ",u+1);
      fprintf(stderr,"\n");
     }
    }
   }
   printf("%.2f,%d,%d,%d,%d,%lld,%d,%d,%d,%d,%d,%d,%d,%.10g,%.10g,%.10g,%.10g,%.10g,%.10g,%.10g,%.10g,%.10g,%d,%d,%d,%.12g\n",
    levels[frames],N,mode,w.total,q,calls,possible,useful,many,three,strict,taken,real,single/scale,whole/scale,
    profit/scale,gain/scale,costpart/scale,risk/scale,windows/scale,singlemax/scale,maximum/scale,retained,both,small,largest);
  }
