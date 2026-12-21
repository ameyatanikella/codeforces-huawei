from replay import *
from branch import counts
core=(d/'chart.inc').read_text()
setting=r'''
 static Chart op;
 int span=atoi(envs("SPAN","18")),keep=atoi(envs("KEEP","6")),width0=atoi(envs("WIDTH","1"));
 double jitter=atof(envs("JITTER","0"));
 toll=.15;slotPrices();edgePrices(s.invQG);makeCandidates();prepareIncoming();
 initQ(6);for(int i=0;i<N;i++)BESTV[i]=-1;
 for(double& z:shock)z=-log(-log((rng.range(1048576)+.5)/1048576.));
 int hit=0,won=0;
 conf=1.;rare=13;
 for(int step=0;step<rep;step++){
  if(!(step&15)){updateCoalitions(s,rng);refreshBad(s);}
  int m=op.pick(s,rng,span,width0),buf[505],l=0,h=0;
  double f=0;
  op.go(s,m,keep,1.,jitter,unsigned(rng.next()),0,1.e-9,buf,l,h,f);
  if(h){
   ++hit;
   auto p=s.p;
   copy(buf+l,buf+h,p.begin()+l);
   if(!validOrder(p))abort();
   ll gi,ei;fullGEi(p,gi,ei);
   double real=(gi-s.Gi)*.001*s.invQG-(ei-s.Ei)*.000002-(fullCost(p)-s.cost)*INV_B;
   if(jitter==0&&abs(real-f*(.001+38*min(.01,s.invQG)))>1.e-9)abort();
   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12){s.init(p);offerBest(s);++won;}
  }
 }
 fprintf(stderr,"chart %d %d %d\n",rep,hit,won);
'''
def change(s,opts=None):
 par=dict(SPAN=16,WIDTH=2,KEEP=4,BEGIN=.2,EVERY=65535,SLACK=0,NOISE=.45,CREDIT=1.)
 names=''
 def val(k):
    nonlocal names
    if opts is not None:return str(opts.get(k,par[k]))
    y=par[k];name='X44'+k
    if name not in names:names+='static const '+('int 'if type(y)is int else 'double ')+name+'='+('atoi' if type(y)==int else 'atof')+'(envs("X_'+k+'","'+str(y)+'"));\n'
    return name
 code='''
 bool run(State&s,WindowPenalty&w,RNG&r,double invT,double pressure,double price){
  int m=pick(s,r,'''+val('SPAN')+','+val('WIDTH')+'''),buf[505],l,h;
  double score,coin=coins[r.next()&4095]/invT;
  go(s,m,'''+val('KEEP')+',price,'+val('NOISE')+'''/(scal*invT),unsigned(r.next()),'''+val('SLACK')+''',0,buf,l,h,score);
  if(!h)return false;
  Move a;a.a=l;a.c=h-1;
  int diff=-w.before(a);
  auto p=s.p;
  for(int i=l;i<h;i++){p[i]=buf[i];diff+=WindowPenalty::distance(p[i],i)*w.multiplier[p[i]];}
  State u;u.init(p);
  double change=u.F()-s.F()-(price-1)*(u.cost-s.cost)*INV_B-pressure*diff;
  if(change+coin*'''+val('CREDIT')+'''<=0||u.cost>B)return false;
  s=std::move(u);w.update(s,a,diff);return true;
 }
'''
 trigger='''   static Chart op;
   if(soft&&frac>='''+val('BEGIN')+'''&&!(iters&'''+val('EVERY')+''')&&op.run(s,win,pivotRng,invT,pressure,price)){
    ++accepted;'''+('++x44;'if '++n44;'in s else '')+'''if(!win.total)offerBest(s);
   }
'''
 src=names+core.rsplit('};',1)[0]+code+'};\n'
 s=s.replace('static void anneal(',src+'static void anneal(')
 s=s.replace('   if(soft&&dual.mode',trigger+'   if(soft&&dual.mode')
 return s
if __name__=='__main__':
 build(core,'chartFrozen',setting)
 (b/'chart.cpp').write_text(change(counts(base())))
