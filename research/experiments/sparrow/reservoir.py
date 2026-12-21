from kagu import *
def account(z,mode=None):
 live=mode is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 src=(d/'reservoir.inc').read_text()
 if live:
  sub(' propagateWindows();',' propagateWindows();reserve0.mode=atoi(envs("MODE","0"));')
  src=src.replace(' int mode=0;', ' int mode=0;long counts=0,owed=0,starts=0,forced=0,checks=0;bool previous=false;double debt=0,top=0,fees=0;')
 else:src=src.replace(' int mode=0;',f' static constexpr int mode={mode};')
 sub('static inline double deltaF(',src+'\nstatic inline double deltaF(')
 sub('return(s.cost+m.dC>B&&m.dC>0)?-numeric_limits<double>::infinity():v;',
     '''return reserve0.ceiling?v+reserve0.delta(s.cost,m.dC):(s.cost+m.dC>B&&m.dC>0)?-numeric_limits<double>::infinity():v;''')
 sub('if(s.cost+dc>B||dg*.001*s.invQG-de*2e-6-price*dc*INV_B+coin<=pressure*delta)', 'if(dg*.001*s.invQG-de*2e-6-price*dc*INV_B+coin+reserve0.delta(s.cost,dc)<=pressure*delta)')
 sub('double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;',
     'double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B+reserve0.delta(s.cost,h.dC);')
 sub(' auto closeWindows=[&](){',''' reserve0.begin(scale);
 auto settle=[&](){
  reserve0.active=false;reserve0.ceiling=B;reserve0.slope=0.;
  if(s.cost>B&&!BEST.p.empty()){
   CHECK
   s=BEST;win.total=0;win.init(s);
  }
 };
 auto closeWindows=[&](){
  if(soft)settle();'''.replace('CHECK','++reserve0.forced;'if live else ''))
 audit='''    if(reserve0.active){
     auto& r=reserve0;r.counts++;
     if(s.cost>B){
      r.owed++;r.starts+=!r.previous;
      double u=(s.cost-B)*INV_B;r.debt+=u;r.top=max(r.top,u);
     }
     r.previous=s.cost>B;r.fees+=r.slope*B;
    }
    if((reserve0.mode&32768)&&!(iters&4095)){
     auto& r=reserve0;++r.checks;
     ll g,e;fullGEi(s.p,g,e);
     if(g!=s.Gi||e!=s.Ei||fullCost(s.p)!=s.cost)abort();
     if(!BEST.p.empty()&&(BEST.cost>B||fullCost(BEST.p)!=BEST.cost||!validOrder(BEST.p)))abort();
     int w=0;
     for(int j=0;j<N;++j)w+=win.distance(s.p[j],j)*win.multiplier[s.p[j]];
     if(w!=win.total)abort();
     if(!r.active&&s.cost>B)abort();
     if(r.active&&!(r.mode&1024)){
      ll dc=ll(scal*B)*((iters&8192)?1:-1);
      double ref=r.slope*(max(0LL,s.cost-B)-max(0LL,s.cost+dc-B));
      double act=r.delta(s.cost,dc);
      if((s.cost+dc<=r.ceiling||dc<=0)?abs(ref-act)>1e-10:isfinite(act))abort();
     }
    }'''if live else ''
 sub('   if(soft&&frac>=adjustAt){','''   if(soft){
    bool previous=reserve0.active;
    reserve0.advance(s,frac,iters);
    if(previous&&!reserve0.active)settle();
    CHECK
   }
   if(soft&&frac>=adjustAt){'''.replace('CHECK',audit))
 sub('if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total>', 'if(BEST_F>f+1e-12&&BEST_F-s.F()+pressure*win.total+((reserve0.mode&1024)?0:reserve0.charge(s.cost))>')
 sub('   if(soft){\n    double u=frac/stopsoft;', '''   if(soft){
    if(reserve0.mode&1024)price+=reserve0.slope*B;
    double u=frac/stopsoft;''')
 if live:
  sub('purse.reset();closeWindows();','''purse.reset();closeWindows();
 {auto& q=reserve0;fprintf(stderr,"reservoir %ld %ld %ld %ld %ld %ld %ld %.10g %.10g %.10g\\n",iters,accepted,q.counts,q.owed,q.starts,q.forced,q.checks,q.debt,q.top,q.fees);}''')
 return z
if __name__=='__main__':
 z=account(kagu())
 if not os.getenv('inspect'):(b/'reservoir.cpp').write_text(z)
 print('reservoir',len(z))
